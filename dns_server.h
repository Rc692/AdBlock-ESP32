#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <WiFiClientSecure.h>
#include "config.h"
#include "ipv6_diagnostics.h"
#include "hash_engine.h"
#include "stats.h"
#include "dns_rewrites.h"

#define DNS_PORT                53
#define DNS_UPSTREAM_LOCALPORT  53531
#define DNS_DISCOVERY_LOCALPORT 53539
#define DNS_MAX_PACKET          512
#if defined(CONFIG_IDF_TARGET_ESP32S2)
  #define DNS_PENDING_SLOTS     8
  #define DNS_CACHE_SLOTS       12
#elif defined(ADBLOCK_ESP32_ENABLE_OTA)
  #define DNS_PENDING_SLOTS     12
  #define DNS_CACHE_SLOTS       64
#else
  #define DNS_PENDING_SLOTS     12
  #define DNS_CACHE_SLOTS       32
#endif
#define DNS_CACHE_MAX_LEN       192
#define DNS_RETRY_MS            600UL
#define DNS_TIMEOUT_MS          1800UL
#define DOH_QUEUE_SIZE          4
#define DOH_MAX_PKT             320

struct DnsPendingSlot {
  bool active;
  bool whitelisted;
  bool retriedSecondary;
  IPAddress clientIp;
  uint16_t clientPort;
  uint16_t origTxId;
  uint16_t upstreamTxId;
  uint16_t qtype;
  uint32_t startMs;
  char domain[128];
  char cacheDomain[128];
  bool hasRewritePrefix;
  uint16_t rewritePrefixLen;
  uint8_t rewritePrefix[DNS_MAX_PACKET];
  uint8_t queryCopy[DNS_MAX_PACKET];
  uint16_t queryLen;
};

struct DohJob {
  bool used;
  bool whitelisted;
  IPAddress clientIp;
  uint16_t clientPort;
  uint16_t origTxId;
  uint16_t qtype;
  uint32_t startMs;
  uint8_t providerIndex;
  char domain[128];
  char cacheDomain[128];
  uint16_t queryLen;
  uint8_t queryBuf[DOH_MAX_PKT];
  bool hasRewritePrefix;
  uint16_t rewritePrefixLen;
  uint8_t rewritePrefix[DNS_MAX_PACKET];
};

// Thread-safe reply handoff: DoHWorker NEVER touches clientUdp directly!
struct DohReply {
  bool failed; // If true, main loop transparently retries via fast UDP so packet NEVER drops!
  bool whitelisted;
  IPAddress clientIp;
  uint16_t clientPort;
  uint16_t origTxId;
  uint16_t qtype;
  uint32_t startMs;
  uint8_t providerIndex;
  char domain[128];
  char cacheDomain[128];
  uint16_t len;
  uint8_t buf[DOH_MAX_PKT];
  bool hasRewritePrefix;
  uint16_t rewritePrefixLen;
  uint8_t rewritePrefix[DNS_MAX_PACKET];
};

struct DnsCacheEntry {
  bool valid;
  uint64_t key;
  uint32_t expiresMs;
  uint32_t lastUsedMs;
  uint16_t len;
  uint8_t payload[DNS_CACHE_MAX_LEN];
};

enum DnsLatencyPath : uint8_t {
  DNS_LATENCY_BLOCKED = 0,
  DNS_LATENCY_CACHE,
  DNS_LATENCY_DOH,
  DNS_LATENCY_UDP,
  DNS_LATENCY_PATH_COUNT
};

struct DnsLatencyMetric {
  uint32_t count = 0;
  uint64_t totalMs = 0;

  void record(uint16_t latencyMs) {
    count++;
    totalMs += latencyMs;
  }

  float averageMs() const {
    return count ? (float)totalMs / (float)count : 0.0f;
  }
};

struct DohProviderMetric {
  uint32_t attempts = 0;
  uint32_t successes = 0;
  uint32_t failures = 0;
  uint64_t totalMs = 0;
  int16_t lastErrorCode = 0;
  void record(bool ok, uint16_t ms, int resultCode) {
    attempts++;
    if (ok) successes++; else failures++;
    totalMs += ms;
    if (!ok) lastErrorCode = (int16_t)resultCode;
  }
  float averageMs() const { return attempts ? (float)totalMs / (float)attempts : 0.0f; }
};

struct DohDiagnosticEvent {
  uint32_t elapsedSinceBootMs;
  uint16_t durationMs;
  uint8_t providerIndex;
  bool succeeded;
  int16_t errorCode;
};

struct ParsedDohUrl {
  char host[96];
  char path[96];
  uint16_t port;
  bool valid;
};

inline bool parseDohUrl(const char *url, ParsedDohUrl &out) {
  memset(&out, 0, sizeof(out));
  if (!url || strncmp(url, "https://", 8) != 0) return false;
  if (!isSafePublicUrl(url, true)) return false;
  const char *p = url + 8;
  const char *slash = strchr(p, '/');
  const char *colon = strchr(p, ':');

  out.port = 443;
  size_t hostLen = 0;
  if (colon && (!slash || colon < slash)) {
    hostLen = (size_t)(colon - p);
    out.port = (uint16_t)atoi(colon + 1);
    if (out.port == 0) out.port = 443;
  } else if (slash) {
    hostLen = (size_t)(slash - p);
  } else {
    hostLen = strlen(p);
  }
  if (hostLen == 0 || hostLen >= sizeof(out.host)) return false;
  memcpy(out.host, p, hostLen);
  out.host[hostLen] = '\0';

  if (slash) safeStrCopy(out.path, slash, sizeof(out.path));
  else safeStrCopy(out.path, "/dns-query", sizeof(out.path));

  out.valid = true;
  return true;
}

// Cybersecurity: Only answer DNS queries originating from private LAN / local subnets
inline bool isPrivateLanIp(const IPAddress &ip) {
#if CONFIG_LWIP_IPV6
  if (ip.type() == IPv6) {
    // Permit local IPv6 clients (ULA and link-local), plus global addresses
    // on the same delegated /64 as the ESP32. This keeps the DNS listener
    // reachable from the LAN without exposing it as an open resolver.
    if ((ip[0] & 0xFE) == 0xFC) return true; // fc00::/7 Unique Local Address
    if (ip[0] == 0xFE && (ip[1] & 0xC0) == 0x80) return true; // fe80::/10
    IPAddress local6 = WiFi.globalIPv6();
    if (local6.type() != IPv6) return false;
    for (uint8_t i = 0; i < 8; i++) if (ip[i] != local6[i]) return false;
    return true;
  }
#endif
  uint8_t a = ip[0], b = ip[1];
  if (a == 192 && b == 168) return true;             // 192.168.0.0/16
  if (a == 10) return true;                          // 10.0.0.0/8
  if (a == 172 && b >= 16 && b <= 31) return true;   // 172.16.0.0/12
  if (a == 169 && b == 254) return true;             // Link-local
  if (a == 127) return true;                         // Loopback
  return false;
}

class AdBlockDnsServer {
public:
  WiFiUDP clientUdp;
  WiFiUDP upstreamUdp;
  WiFiUDP discoveryUdp;

  bool running = false;
  bool clientSocketBindOk = false;
  bool captivePortalMode = false;
  IPAddress captiveIp = IPAddress(192, 168, 4, 1);

  DnsPendingSlot pending[DNS_PENDING_SLOTS];
  DnsCacheEntry cache[DNS_CACHE_SLOTS];
  uint16_t nextTxId = 0x1000;

  // Monotonic pause timer (immune to NTP clock jumps!)
  uint32_t pauseUntilUptimeSec = 0;

  // Thread-safe DoH request + reply queues
  DohJob dohQueue[DOH_QUEUE_SIZE];
  uint8_t dohHead = 0;
  uint8_t dohTail = 0;

  DohReply dohReplyQueue[DOH_QUEUE_SIZE];
  uint8_t dohReplyHead = 0;
  uint8_t dohReplyTail = 0;

  SemaphoreHandle_t dnsMutex = nullptr;
  TaskHandle_t dohTaskHandle = nullptr;
  volatile bool dohPausedForSync = false;
  volatile bool dohResetRequested = false;
  volatile bool dohConnected = false;
  volatile bool dohTlsActive = false;
  volatile uint32_t dohQueriesServed = 0;
  volatile uint32_t dohErrors = 0;
  DohProviderMetric dohProviderMetrics[2];
  volatile uint32_t dohUdpFallbacks = 0;
  static const uint8_t DOH_DIAGNOSTIC_CAPACITY = 64;
  DohDiagnosticEvent dohDiagnostics[DOH_DIAGNOSTIC_CAPACITY] = {};
  uint8_t dohDiagnosticHead = 0;
  uint8_t dohDiagnosticCount = 0;
  DnsLatencyMetric latencyByPath[DNS_LATENCY_PATH_COUNT];

  void recordLatency(DnsLatencyPath path, uint16_t latencyMs) {
    if (path < DNS_LATENCY_PATH_COUNT) latencyByPath[path].record(latencyMs);
  }

  void recordDohDiagnostic(uint8_t provider, bool succeeded, int16_t errorCode, uint16_t durationMs) {
    if (dnsMutex) xSemaphoreTake(dnsMutex, portMAX_DELAY);
    DohDiagnosticEvent &event = dohDiagnostics[dohDiagnosticHead];
    event.elapsedSinceBootMs = millis();
    event.durationMs = durationMs;
    event.providerIndex = provider;
    event.succeeded = succeeded;
    event.errorCode = succeeded ? 0 : errorCode;
    dohDiagnosticHead = (uint8_t)((dohDiagnosticHead + 1) % DOH_DIAGNOSTIC_CAPACITY);
    if (dohDiagnosticCount < DOH_DIAGNOSTIC_CAPACITY) dohDiagnosticCount++;
    if (dnsMutex) xSemaphoreGive(dnsMutex);
  }

  void getRecentDohDiagnosticCounts(uint8_t provider, uint8_t &attempts, uint8_t &failures) {
    attempts = 0;
    failures = 0;
    if (dnsMutex) xSemaphoreTake(dnsMutex, portMAX_DELAY);
    uint8_t first = (uint8_t)((dohDiagnosticHead + DOH_DIAGNOSTIC_CAPACITY - dohDiagnosticCount) % DOH_DIAGNOSTIC_CAPACITY);
    for (uint8_t i = 0; i < dohDiagnosticCount; i++) {
      const DohDiagnosticEvent &event = dohDiagnostics[(first + i) % DOH_DIAGNOSTIC_CAPACITY];
      if (event.providerIndex != provider) continue;
      attempts++;
      if (!event.succeeded) failures++;
    }
    if (dnsMutex) xSemaphoreGive(dnsMutex);
  }

  String dohDiagnosticsCsv() {
    String csv = "tempo_desde_boot_ms,provedor,resultado,codigo_erro,duracao_ms\r\n";
    if (dnsMutex) xSemaphoreTake(dnsMutex, portMAX_DELAY);
    uint8_t first = (uint8_t)((dohDiagnosticHead + DOH_DIAGNOSTIC_CAPACITY - dohDiagnosticCount) % DOH_DIAGNOSTIC_CAPACITY);
    for (uint8_t i = 0; i < dohDiagnosticCount; i++) {
      const DohDiagnosticEvent &event = dohDiagnostics[(first + i) % DOH_DIAGNOSTIC_CAPACITY];
      csv += String(event.elapsedSinceBootMs) + ",";
      csv += event.providerIndex == 0 ? "primario," : "backup,";
      csv += event.succeeded ? "ok,0," : "falha," + String(event.errorCode) + ",";
      csv += String(event.durationMs) + "\r\n";
    }
    if (dnsMutex) xSemaphoreGive(dnsMutex);
    return csv;
  }

  // Discovery timer
  uint32_t lastProbeMs = 0;
  uint16_t discoveryTxId = 0x7700;
  uint32_t pendingProbeIp[4] = {0, 0, 0, 0};
  uint16_t pendingProbeTx[4] = {0, 0, 0, 0};

  volatile bool blockedPulseFlag = false;

  void begin(bool captiveMode, IPAddress portalIp = IPAddress(192, 168, 4, 1)) {
    if (!dnsMutex) dnsMutex = xSemaphoreCreateMutex();
    stop();
    captivePortalMode = captiveMode;
    captiveIp = portalIp;
    memset(pending, 0, sizeof(pending));
    memset(dohQueue, 0, sizeof(dohQueue));
    memset(dohReplyQueue, 0, sizeof(dohReplyQueue));
    dohHead = dohTail = 0;
    dohReplyHead = dohReplyTail = 0;
    clearCache();

    // Arduino-ESP32 3.x opens a dual-stack UDP socket for IN6ADDR_ANY,
    // accepting both IPv4 and IPv6 DNS clients on the same port.
#if CONFIG_LWIP_IPV6
    clientSocketBindOk = clientUdp.begin(IN6ADDR_ANY, DNS_PORT) != 0;
#else
    clientSocketBindOk = clientUdp.begin(DNS_PORT) != 0;
#endif
    if (!captiveMode) {
      upstreamUdp.begin(DNS_UPSTREAM_LOCALPORT);
      discoveryUdp.begin(DNS_DISCOVERY_LOCALPORT);
      ensureDohTaskStarted();
    }
    running = true;
  }

  void stop() {
    if (running) {
      clientUdp.stop();
      upstreamUdp.stop();
      discoveryUdp.stop();
      clientSocketBindOk = false;
      running = false;
    }
  }

  void pauseDoHForSync(bool pause) {
    dohPausedForSync = pause;
    if (pause) {
      dohResetRequested = true;
    } else if (!captivePortalMode && running) {
      ensureDohTaskStarted();
    }
  }

  bool isDohTlsFree() const { return !dohTlsActive && (dohTaskHandle == nullptr); }

  void notifyUpstreamConfigChanged() {
    dohResetRequested = true;
    clearCache();
  }

  void clearCache() {
    memset(cache, 0, sizeof(cache));
  }

  uint16_t getCacheUsedCount() const {
    uint32_t now = millis();
    uint16_t c = 0;
    for (int i = 0; i < DNS_CACHE_SLOTS; i++) {
      if (cache[i].valid && (int32_t)(cache[i].expiresMs - now) > 0) c++;
    }
    return c;
  }

  void setPauseSeconds(uint32_t seconds) {
    if (seconds == 0) {
      pauseUntilUptimeSec = 0;
    } else {
      pauseUntilUptimeSec = (millis() / 1000UL) + seconds;
    }
  }

  uint32_t getPauseRemainingSec() {
    if (!gConfig.protectionEnabled || pauseUntilUptimeSec == 0) return 0;
    uint32_t nowSec = millis() / 1000UL;
    if (nowSec >= pauseUntilUptimeSec) {
      pauseUntilUptimeSec = 0;
      return 0;
    }
    return pauseUntilUptimeSec - nowSec;
  }

  bool isProtectionActiveNow() {
    if (!gConfig.protectionEnabled) return false;
    if (pauseUntilUptimeSec > 0) {
      uint32_t nowSec = millis() / 1000UL;
      if (nowSec < pauseUntilUptimeSec) return false;
      pauseUntilUptimeSec = 0;
    }
    return true;
  }

  void handle() {
    if (!running) return;

    // 1. Drain finished DoH replies on the MAIN thread (100% thread-safe WiFiUDP!)
    if (!captivePortalMode) {
      drainDohReplies();
    }

    // 2. Handle UDP upstream responses
    if (!captivePortalMode) {
      for (int iter = 0; iter < 8; iter++) {
        int pktLen = upstreamUdp.parsePacket();
        if (pktLen <= 0) break;
        handleUpstreamPacket(pktLen);
      }
    }

    // 3. Handle incoming client DNS queries on Port 53
    for (int iter = 0; iter < 6; iter++) {
      int pktLen = clientUdp.parsePacket();
      if (pktLen <= 0) break;
      handleClientPacket(pktLen);
    }

    // 4. Sweep pending UDP slots + LAN device name discovery
    if (!captivePortalMode) {
      sweepPendingSlots();
      handleDeviceDiscovery();
    }
  }

private:
  uint8_t pktBuf[DNS_MAX_PACKET];

  void ensureDohTaskStarted() {
    if (dohTaskHandle == nullptr && !dohPausedForSync) {
      xTaskCreate(dohWorkerTrampoline, "DoHWorker", 10240, this, 1, &dohTaskHandle);
    }
  }

  // ==========================================================================
  // Thread-safe DoH Queues (Zero concurrent WiFiUDP access!)
  // ==========================================================================
  uint8_t getDohQueueDepth() {
    uint8_t d = 0;
    if (dnsMutex) xSemaphoreTake(dnsMutex, portMAX_DELAY);
    d = (uint8_t)((dohHead + DOH_QUEUE_SIZE - dohTail) % DOH_QUEUE_SIZE);
    if (dnsMutex) xSemaphoreGive(dnsMutex);
    return d;
  }

  bool enqueueDohJob(const IPAddress &cip, uint16_t cport, uint16_t origTxId, uint16_t qtype,
                     bool whitelisted, uint32_t startMs, const char *domain,
                     const uint8_t *rawQuery, int queryLen, const char *cacheDomain = nullptr,
                     const uint8_t *rewritePrefix = nullptr, uint16_t rewritePrefixLen = 0) {
    if (queryLen <= 12 || queryLen > DOH_MAX_PKT) return false;
    bool ok = false;
    if (dnsMutex) xSemaphoreTake(dnsMutex, portMAX_DELAY);
    uint8_t depth = (uint8_t)((dohHead + DOH_QUEUE_SIZE - dohTail) % DOH_QUEUE_SIZE);
    // Burst guard: if >= 2 jobs already queued, overflow cleanly to fast UDP!
    if (depth < 2) {
      uint8_t nextHead = (uint8_t)((dohHead + 1) % DOH_QUEUE_SIZE);
      if (nextHead != dohTail) {
        DohJob &j = dohQueue[dohHead];
        j.used = true;
        j.whitelisted = whitelisted;
        j.clientIp = cip;
        j.clientPort = cport;
        j.origTxId = origTxId;
        j.qtype = qtype;
        j.startMs = startMs;
        j.providerIndex = 0;
        safeStrCopy(j.domain, domain, sizeof(j.domain));
        safeStrCopy(j.cacheDomain, cacheDomain ? cacheDomain : domain, sizeof(j.cacheDomain));
        j.queryLen = (uint16_t)queryLen;
        memcpy(j.queryBuf, rawQuery, queryLen);
        j.queryBuf[0] = 0;
        j.queryBuf[1] = 0;
        j.hasRewritePrefix = rewritePrefix && rewritePrefixLen > 0 && rewritePrefixLen <= DNS_MAX_PACKET;
        j.rewritePrefixLen = j.hasRewritePrefix ? rewritePrefixLen : 0;
        if (j.hasRewritePrefix) memcpy(j.rewritePrefix, rewritePrefix, rewritePrefixLen);
        dohHead = nextHead;
        ok = true;
      }
    }
    if (dnsMutex) xSemaphoreGive(dnsMutex);
    return ok;
  }

  bool dequeueDohJob(DohJob &out) {
    bool found = false;
    if (dnsMutex) xSemaphoreTake(dnsMutex, portMAX_DELAY);
    if (dohTail != dohHead) {
      out = dohQueue[dohTail];
      dohQueue[dohTail].used = false;
      dohTail = (uint8_t)((dohTail + 1) % DOH_QUEUE_SIZE);
      found = true;
    }
    if (dnsMutex) xSemaphoreGive(dnsMutex);
    return found;
  }

  void pushDohReply(const DohJob &job, const uint8_t *buf, uint16_t len, bool failed) {
    if (dnsMutex) xSemaphoreTake(dnsMutex, portMAX_DELAY);
    uint8_t nextHead = (uint8_t)((dohReplyHead + 1) % DOH_QUEUE_SIZE);
    if (nextHead != dohReplyTail) {
      DohReply &r = dohReplyQueue[dohReplyHead];
      r.failed = failed;
      r.whitelisted = job.whitelisted;
      r.clientIp = job.clientIp;
      r.clientPort = job.clientPort;
      r.origTxId = job.origTxId;
      r.qtype = job.qtype;
      r.startMs = job.startMs;
      r.providerIndex = job.providerIndex;
      safeStrCopy(r.domain, job.domain, sizeof(r.domain));
      safeStrCopy(r.cacheDomain, job.cacheDomain, sizeof(r.cacheDomain));
      r.len = (len <= DOH_MAX_PKT) ? len : DOH_MAX_PKT;
      if (buf && r.len > 0) memcpy(r.buf, buf, r.len);
      r.hasRewritePrefix = job.hasRewritePrefix;
      r.rewritePrefixLen = job.rewritePrefixLen;
      if (r.hasRewritePrefix) memcpy(r.rewritePrefix, job.rewritePrefix, r.rewritePrefixLen);
      dohReplyHead = nextHead;
    }
    if (dnsMutex) xSemaphoreGive(dnsMutex);
  }

  void drainDohReplies() {
    DohReply r;
    for (int iter = 0; iter < 6; iter++) {
      bool has = false;
      if (dnsMutex) xSemaphoreTake(dnsMutex, portMAX_DELAY);
      if (dohReplyTail != dohReplyHead) {
        r = dohReplyQueue[dohReplyTail];
        dohReplyTail = (uint8_t)((dohReplyTail + 1) % DOH_QUEUE_SIZE);
        has = true;
      }
      if (dnsMutex) xSemaphoreGive(dnsMutex);
      if (!has) break;

      if (r.failed) {
        dohUdpFallbacks++;
        // Transparent failover to fast UDP upstream so the client NEVER loses internet!
        forwardQueryViaUdp(r.clientIp, r.clientPort, r.origTxId, r.qtype,
                           r.whitelisted, r.startMs, r.domain, r.buf, r.len,
                           r.cacheDomain, r.hasRewritePrefix ? r.rewritePrefix : nullptr,
                           r.rewritePrefixLen);
      } else if (r.len >= 12) {
        storeInCache(r.cacheDomain, r.qtype, r.buf, r.len);
        uint8_t rewrittenReply[DNS_MAX_PACKET];
        uint8_t *reply = r.buf;
        uint16_t replyLen = r.len;
        if (r.hasRewritePrefix) {
          if (!composeRewriteUpstreamReply(r.rewritePrefix, r.rewritePrefixLen, r.buf, r.len,
                                           r.origTxId, r.qtype, r.cacheDomain, rewrittenReply, replyLen)) {
            sendRewriteServFail(r.rewritePrefix, r.rewritePrefixLen, r.clientIp, r.clientPort);
            continue;
          }
          reply = rewrittenReply;
        } else {
          reply[0] = (uint8_t)(r.origTxId >> 8);
          reply[1] = (uint8_t)(r.origTxId & 0xFF);
        }
        clientUdp.beginPacket(r.clientIp, r.clientPort);
        clientUdp.write(reply, replyLen);
        clientUdp.endPacket();

        uint16_t lat = (uint16_t)min((uint32_t)65535UL, millis() - r.startMs);
        recordLatency(DNS_LATENCY_DOH, lat);
        gStats.recordQuery(r.domain, r.clientIp, r.qtype,
                           r.whitelisted ? QS_WHITELISTED : QS_ALLOWED, lat);
      }
    }
  }

  static void dohWorkerTrampoline(void *param) {
    AdBlockDnsServer *self = (AdBlockDnsServer *)param;
    self->runDohWorkerLoop();
  }

  int readHttpLine(WiFiClientSecure &cli, char *buf, size_t maxLen, uint32_t timeoutMs) {
    size_t pos = 0;
    uint32_t start = millis();
    while ((millis() - start) < timeoutMs) {
      if (cli.available()) {
        int c = cli.read();
        if (c < 0) break;
        if (c == '\n') {
          if (pos > 0 && buf[pos - 1] == '\r') pos--;
          buf[pos] = '\0';
          return (int)pos;
        }
        if (pos + 1 < maxLen) buf[pos++] = (char)c;
      } else {
        if (!cli.connected()) break;
        vTaskDelay(1);
      }
    }
    buf[pos] = '\0';
    return -1;
  }

  int readExactBytes(WiFiClientSecure &cli, uint8_t *dst, int count, uint32_t timeoutMs) {
    int got = 0;
    uint32_t start = millis();
    while (got < count && (millis() - start) < timeoutMs) {
      int avail = cli.available();
      if (avail > 0) {
        int want = count - got;
        if (want > avail) want = avail;
        int n = cli.read(dst + got, want);
        if (n > 0) got += n;
      } else {
        if (!cli.connected()) break;
        vTaskDelay(1);
      }
    }
    return got;
  }

  int executeDohExchange(WiFiClientSecure &cli, const ParsedDohUrl &u,
                         const uint8_t *query, uint16_t queryLen,
                         uint8_t *respOut, int respMax, bool &connClose) {
    connClose = false;
    if (!cli.connected()) {
      cli.setInsecure();
      cli.setTimeout(3);
      if (!cli.connect(u.host, u.port)) return -1;
    }

    char reqHdr[320];
    int hdrLen = snprintf(reqHdr, sizeof(reqHdr),
      "POST %s HTTP/1.1\r\n"
      "Host: %s\r\n"
      "Content-Type: application/dns-message\r\n"
      "Accept: application/dns-message\r\n"
      "Content-Length: %u\r\n"
      "Connection: keep-alive\r\n\r\n",
      u.path, u.host, (unsigned)queryLen);

    if (cli.write((const uint8_t *)reqHdr, hdrLen) != (size_t)hdrLen) return -2;
    if (cli.write(query, queryLen) != queryLen) return -2;

    char line[160];
    if (readHttpLine(cli, line, sizeof(line), 1200) < 0) return -3;
    int statusCode = 0;
    char *sp = strchr(line, ' ');
    if (sp) statusCode = atoi(sp + 1);
    if (statusCode != 200) { connClose = true; return -4; }

    int contentLen = -1;
    bool chunked = false;
    while (true) {
      int l = readHttpLine(cli, line, sizeof(line), 1200);
      if (l < 0) return -5;
      if (l == 0) break;
      if (strncasecmp(line, "Content-Length:", 15) == 0) contentLen = atoi(line + 15);
      else if (strncasecmp(line, "Transfer-Encoding:", 18) == 0 && strcasestr(line, "chunked")) chunked = true;
      else if (strncasecmp(line, "Connection:", 11) == 0 && strcasestr(line, "close")) connClose = true;
    }

    int respLen = 0;
    if (chunked) {
      while (true) {
        if (readHttpLine(cli, line, sizeof(line), 1200) < 0) return -6;
        int chunkSize = (int)strtol(line, nullptr, 16);
        if (chunkSize <= 0) { readHttpLine(cli, line, sizeof(line), 800); break; }
        int toStore = chunkSize;
        if (respLen + toStore > respMax) toStore = respMax - respLen;
        if (toStore > 0) {
          int got = readExactBytes(cli, respOut + respLen, toStore, 1200);
          if (got != toStore) return -6;
          respLen += got;
        }
        int discard = chunkSize - toStore;
        uint8_t sink[32];
        while (discard > 0) {
          int d = discard > 32 ? 32 : discard;
          int got = readExactBytes(cli, sink, d, 1500);
          if (got <= 0) break;
          discard -= got;
        }
        readHttpLine(cli, line, sizeof(line), 800);
      }
    } else if (contentLen > 0) {
      if (contentLen > respMax) { connClose = true; return -9; }
      respLen = readExactBytes(cli, respOut, contentLen, 1200);
      if (respLen != contentLen) return -7;
    } else {
      connClose = true;
      return -8;
    }

    return respLen;
  }

  void runDohWorkerLoop() {
    WiFiClientSecure *tls = nullptr;
    char activeUrl[160] = "";
    uint32_t lastUsedMs = 0;
    uint8_t respBuf[DOH_MAX_PKT];
    DohJob job;

    while (true) {
      bool shouldClose = dohPausedForSync || dohResetRequested ||
                         (gConfig.upstreamMode != 0) ||
                         (WiFi.status() != WL_CONNECTED) ||
                         (tls && tls->connected() && (millis() - lastUsedMs > 45000UL));
      if (shouldClose && tls) {
        tls->stop();
        delete tls;
        tls = nullptr;
        dohConnected = false;
        dohTlsActive = false;
        activeUrl[0] = '\0';
        dohResetRequested = false;
      }

      // Exit task completely during GitHub Sync to free stack + TLS heap!
      // Drain any remaining queued jobs with failed=true for instant UDP failover.
      if (dohPausedForSync) {
        while (dequeueDohJob(job)) {
          pushDohReply(job, job.queryBuf, job.queryLen, true);
        }
        dohTlsActive = false;
        dohTaskHandle = nullptr;
        vTaskDelete(nullptr);
        return;
      }

      if (gConfig.upstreamMode != 0 || WiFi.status() != WL_CONNECTED) {
        dohTlsActive = false;
        vTaskDelay(pdMS_TO_TICKS(50));
        continue;
      }

      if (!dequeueDohJob(job)) {
        vTaskDelay(pdMS_TO_TICKS(8));
        continue;
      }

      if ((millis() - job.startMs) > 1200UL) {
        // Too old in DoH queue -> fail over to fast UDP!
        pushDohReply(job, job.queryBuf, job.queryLen, true);
        continue;
      }

      const char *urls[2] = { gConfig.dohUrl1, gConfig.dohUrl2 };
      int respLen = -1;

      for (int attempt = 0; attempt < 2; attempt++) {
        const char *targetUrl = urls[attempt];
        if (!targetUrl || targetUrl[0] == '\0') continue;
        ParsedDohUrl parsed;
        if (!parseDohUrl(targetUrl, parsed)) continue;
        job.providerIndex = (uint8_t)attempt;

        if (!tls) {
          tls = new WiFiClientSecure();
          if (tls) dohTlsActive = true;
        }
        if (!tls) break;

        if (strcmp(activeUrl, targetUrl) != 0) {
          tls->stop();
          safeStrCopy(activeUrl, targetUrl, sizeof(activeUrl));
        }

        bool connClose = false;
        uint32_t providerStartMs = millis();
        respLen = executeDohExchange(*tls, parsed, job.queryBuf, job.queryLen, respBuf, DOH_MAX_PKT, connClose);
        if (respLen < 12) {
          tls->stop();
          respLen = executeDohExchange(*tls, parsed, job.queryBuf, job.queryLen, respBuf, DOH_MAX_PKT, connClose);
        }

        if (connClose) { tls->stop(); dohConnected = false; }
        else if (respLen >= 12) { dohConnected = true; lastUsedMs = millis(); }

        dohProviderMetrics[attempt].record(respLen >= 12,
          (uint16_t)min((uint32_t)65535UL, millis() - providerStartMs), respLen);
        recordDohDiagnostic((uint8_t)attempt, respLen >= 12, (int16_t)respLen,
          (uint16_t)min((uint32_t)65535UL, millis() - providerStartMs));
        if (respLen >= 12) break;
      }

      if (respLen >= 12) {
        dohQueriesServed++;
        pushDohReply(job, respBuf, (uint16_t)respLen, false);
      } else {
        dohErrors++;
        // NEVER silently drop! Hand back to main loop for instant UDP failover
        pushDohReply(job, job.queryBuf, job.queryLen, true);
      }
      vTaskDelay(1);
    }
  }

  // ==========================================================================
  // Automatic LAN Device Name Discovery (NetBIOS NBSTAT + Router PTR + mDNS PTR)
  // ==========================================================================
  void sendNetbiosProbe(const IPAddress &targetIp) {
    static const uint8_t nbstat[50] = {
      0xA5, 0x5A, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x20, 0x43, 0x4B, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
      0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
      0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x00,
      0x00, 0x21, 0x00, 0x01
    };
    discoveryUdp.beginPacket(targetIp, 137);
    discoveryUdp.write(nbstat, sizeof(nbstat));
    discoveryUdp.endPacket();
  }

  void sendReversePtrProbe(const IPAddress &targetIp, const IPAddress &dnsTarget, uint16_t port) {
    char revName[48];
    snprintf(revName, sizeof(revName), "%u.%u.%u.%u.in-addr.arpa",
             targetIp[3], targetIp[2], targetIp[1], targetIp[0]);

    uint8_t q[96];
    memset(q, 0, sizeof(q));
    uint16_t tx = ++discoveryTxId;
    q[0] = (uint8_t)(tx >> 8);
    q[1] = (uint8_t)(tx & 0xFF);
    q[2] = 0x01;
    q[5] = 0x01;

    int pos = 12;
    const char *p = revName;
    while (*p && pos < 80) {
      const char *dot = strchr(p, '.');
      size_t l = dot ? (size_t)(dot - p) : strlen(p);
      q[pos++] = (uint8_t)l;
      memcpy(q + pos, p, l);
      pos += (int)l;
      if (!dot) break;
      p = dot + 1;
    }
    q[pos++] = 0x00;
    q[pos++] = 0x00; q[pos++] = 0x0C;
    q[pos++] = 0x00; q[pos++] = 0x01;

    uint8_t slot = (uint8_t)(tx & 3);
    pendingProbeTx[slot] = tx;
    pendingProbeIp[slot] = (uint32_t)targetIp;

    discoveryUdp.beginPacket(dnsTarget, port);
    discoveryUdp.write(q, pos);
    discoveryUdp.endPacket();
  }

  bool decodeDnsName(const uint8_t *buf, int len, int offset, char *out, size_t outMax) {
    size_t outPos = 0;
    int pos = offset;
    int jumps = 0;
    bool first = true;
    while (pos < len && jumps < 8) {
      uint8_t l = buf[pos];
      if (l == 0) break;
      if ((l & 0xC0) == 0xC0) {
        if (pos + 1 >= len) return false;
        pos = ((l & 0x3F) << 8) | buf[pos + 1];
        jumps++;
        continue;
      }
      pos++;
      if (pos + l > len) return false;
      if (!first && outPos + 1 < outMax) out[outPos++] = '.';
      first = false;
      for (uint8_t i = 0; i < l && outPos + 1 < outMax; i++) out[outPos++] = (char)buf[pos++];
    }
    out[outPos] = '\0';
    return outPos > 0;
  }

  void handleDeviceDiscovery() {
    for (int iter = 0; iter < 4; iter++) {
      int n = discoveryUdp.parsePacket();
      if (n <= 0) break;
      uint8_t buf[300];
      if (n > (int)sizeof(buf)) n = sizeof(buf);
      int len = discoveryUdp.read(buf, n);
      IPAddress srcIp = discoveryUdp.remoteIP();
      uint16_t srcPort = discoveryUdp.remotePort();

      if (srcPort == 137 && len >= 75 && buf[0] == 0xA5 && buf[1] == 0x5A) {
        uint8_t numNames = buf[56];
        if (numNames > 0 && 57 + 18 <= len) {
          for (uint8_t k = 0; k < numNames && (57 + (k + 1) * 18) <= len; k++) {
            const uint8_t *entry = buf + 57 + k * 18;
            uint8_t suffix = entry[15];
            uint16_t flags = ((uint16_t)entry[16] << 8) | entry[17];
            bool isGroup = (flags & 0x8000) != 0;
            if (!isGroup && (suffix == 0x00 || suffix == 0x20)) {
              char nbName[16];
              memcpy(nbName, entry, 15);
              nbName[15] = '\0';
              int end = 14;
              while (end >= 0 && nbName[end] == ' ') nbName[end--] = '\0';
              if (nbName[0] != '\0') { gStats.setDiscoveredClientName((uint32_t)srcIp, nbName); break; }
            }
          }
        }
      } else if ((srcPort == 53 || srcPort == 5353) && len > 20) {
        uint16_t tx = ((uint16_t)buf[0] << 8) | buf[1];
        uint16_t qd = ((uint16_t)buf[4] << 8) | buf[5];
        uint16_t an = ((uint16_t)buf[6] << 8) | buf[7];
        if (an == 0) continue;

        uint32_t mappedIp = (srcPort == 5353) ? (uint32_t)srcIp : 0;
        if (mappedIp == 0) {
          for (int s = 0; s < 4; s++) {
            if (pendingProbeTx[s] == tx) { mappedIp = pendingProbeIp[s]; break; }
          }
        }
        if (mappedIp == 0) continue;

        int pos = 12;
        for (uint16_t q = 0; q < qd && pos < len; q++) {
          while (pos < len) {
            uint8_t l = buf[pos];
            if (l == 0) { pos++; break; }
            if ((l & 0xC0) == 0xC0) { pos += 2; break; }
            pos += l + 1;
          }
          pos += 4;
        }
        for (uint16_t a = 0; a < an && pos < len; a++) {
          while (pos < len) {
            uint8_t l = buf[pos];
            if (l == 0) { pos++; break; }
            if ((l & 0xC0) == 0xC0) { pos += 2; break; }
            pos += l + 1;
          }
          if (pos + 10 > len) break;
          uint16_t rtype = ((uint16_t)buf[pos] << 8) | buf[pos + 1];
          uint16_t rdlen = ((uint16_t)buf[pos + 8] << 8) | buf[pos + 9];
          pos += 10;
          if (rtype == 12 && pos < len) {
            char host[48];
            if (decodeDnsName(buf, len, pos, host, sizeof(host))) {
              gStats.setDiscoveredClientName(mappedIp, host);
              break;
            }
          }
          pos += rdlen;
        }
      }
    }

    uint32_t now = millis();
    if (now - lastProbeMs >= 1800UL && WiFi.status() == WL_CONNECTED) {
      lastProbeMs = now;
      uint32_t nextIpRaw = gStats.popNextClientToProbe();
      if (nextIpRaw != 0) {
        IPAddress targetIp(nextIpRaw);
        sendNetbiosProbe(targetIp);
        IPAddress gw = WiFi.gatewayIP();
        if ((uint32_t)gw != 0) sendReversePtrProbe(targetIp, gw, 53);
        sendReversePtrProbe(targetIp, targetIp, 5353);
      }
    }
  }

  // ==========================================================================
  // DNS Packet Parsing, Replies & Cache (Main Thread Only!)
  // ==========================================================================
  bool parseQuestion(const uint8_t *buf, int len, char *domainOut, size_t domainMax,
                     uint16_t &qtype, uint16_t &qclass, int &qEndOffset) {
    if (len < 17) return false;
    uint16_t qdCount = ((uint16_t)buf[4] << 8) | buf[5];
    if (qdCount == 0) return false;

    int pos = 12;
    size_t outPos = 0;
    bool firstLabel = true;

    while (pos < len) {
      uint8_t labelLen = buf[pos++];
      if (labelLen == 0) break;
      if ((labelLen & 0xC0) != 0) return false;
      if (labelLen > 63 || pos + labelLen > len) return false;

      if (!firstLabel) {
        if (outPos + 1 >= domainMax) return false;
        domainOut[outPos++] = '.';
      }
      if (outPos + labelLen >= domainMax) return false;
      firstLabel = false;

      for (uint8_t i = 0; i < labelLen; i++) {
        char c = (char)buf[pos++];
        if (c >= 'A' && c <= 'Z') c = (char)(c + 32);
        if (outPos + 1 < domainMax) domainOut[outPos++] = c;
      }
    }
    domainOut[outPos] = '\0';

    if (pos + 4 > len) return false;
    qtype  = ((uint16_t)buf[pos] << 8) | buf[pos + 1];
    qclass = ((uint16_t)buf[pos + 2] << 8) | buf[pos + 3];
    qEndOffset = pos + 4;
    return outPos > 0;
  }

  void sendCaptiveReply(const IPAddress &cip, uint16_t cport, int qEndOffset, uint16_t qtype) {
    pktBuf[2] = 0x81; pktBuf[3] = 0x80;
    pktBuf[4] = 0x00; pktBuf[5] = 0x01;
    pktBuf[8] = 0x00; pktBuf[9] = 0x00;
    pktBuf[10] = 0x00; pktBuf[11] = 0x00;

    int respLen = qEndOffset;
    if (qtype == 1 && respLen + 16 <= DNS_MAX_PACKET) {
      pktBuf[6] = 0x00; pktBuf[7] = 0x01;
      pktBuf[respLen++] = 0xC0; pktBuf[respLen++] = 0x0C;
      pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x01;
      pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x01;
      pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x00;
      pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x1E;
      pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x04;
      pktBuf[respLen++] = captiveIp[0]; pktBuf[respLen++] = captiveIp[1];
      pktBuf[respLen++] = captiveIp[2]; pktBuf[respLen++] = captiveIp[3];
    } else {
      pktBuf[6] = 0x00; pktBuf[7] = 0x00;
    }

    clientUdp.beginPacket(cip, cport);
    clientUdp.write(pktBuf, respLen);
    clientUdp.endPacket();
  }

  void sendBlockedReply(const IPAddress &cip, uint16_t cport, int qEndOffset, uint16_t qtype) {
    pktBuf[2] = 0x81;
    pktBuf[4] = 0x00; pktBuf[5] = 0x01;
    pktBuf[8] = 0x00; pktBuf[9] = 0x00;
    pktBuf[10] = 0x00; pktBuf[11] = 0x00;

    int respLen = qEndOffset;
    if (gConfig.blockMode == 1) {
      pktBuf[3] = 0x83; // NXDOMAIN
      pktBuf[6] = 0x00; pktBuf[7] = 0x00;
    } else {
      pktBuf[3] = 0x80; // 0.0.0.0 / :: / NODATA
      if (qtype == 1 && respLen + 16 <= DNS_MAX_PACKET) {
        pktBuf[6] = 0x00; pktBuf[7] = 0x01;
        pktBuf[respLen++] = 0xC0; pktBuf[respLen++] = 0x0C;
        pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x01;
        pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x01;
        pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x00;
        pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x1E;
        pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x04;
        pktBuf[respLen++] = 0; pktBuf[respLen++] = 0;
        pktBuf[respLen++] = 0; pktBuf[respLen++] = 0;
      } else if (qtype == 28 && gConfig.blockIPv6Ads && respLen + 28 <= DNS_MAX_PACKET) {
        pktBuf[6] = 0x00; pktBuf[7] = 0x01;
        pktBuf[respLen++] = 0xC0; pktBuf[respLen++] = 0x0C;
        pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x1C;
        pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x01;
        pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x00;
        pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x1E;
        pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x10;
        for (int i = 0; i < 16; i++) pktBuf[respLen++] = 0;
      } else {
        pktBuf[6] = 0x00; pktBuf[7] = 0x00;
      }
    }

    clientUdp.beginPacket(cip, cport);
    clientUdp.write(pktBuf, respLen);
    clientUdp.endPacket();
  }

  uint64_t makeCacheKey(const char *domain, uint16_t qtype) const {
    return fnv1a64(domain) ^ ((uint64_t)qtype * 0x9E3779B97F4A7C15ULL);
  }

  bool tryServeFromCache(const char *domain, uint16_t qtype, uint16_t origTxId,
                         const IPAddress &cip, uint16_t cport) {
    if (!gConfig.cacheEnabled) return false;
    uint64_t key = makeCacheKey(domain, qtype);
    uint32_t now = millis();

    for (int i = 0; i < DNS_CACHE_SLOTS; i++) {
      if (cache[i].valid && cache[i].key == key) {
        if ((int32_t)(cache[i].expiresMs - now) > 0) {
          cache[i].lastUsedMs = now;
          uint8_t reply[DNS_CACHE_MAX_LEN];
          memcpy(reply, cache[i].payload, cache[i].len);
          reply[0] = (uint8_t)(origTxId >> 8);
          reply[1] = (uint8_t)(origTxId & 0xFF);
          clientUdp.beginPacket(cip, cport);
          clientUdp.write(reply, cache[i].len);
          clientUdp.endPacket();
          return true;
        } else {
          cache[i].valid = false;
        }
      }
    }
    return false;
  }

  uint32_t extractMinTtl(const uint8_t *buf, int len) const {
    if (len < 12) return 60;
    uint16_t qd = ((uint16_t)buf[4] << 8) | buf[5];
    uint16_t an = ((uint16_t)buf[6] << 8) | buf[7];
    if (an == 0) return 30;

    int pos = 12;
    for (uint16_t q = 0; q < qd && pos < len; q++) {
      while (pos < len) {
        uint8_t l = buf[pos];
        if (l == 0) { pos++; break; }
        if ((l & 0xC0) == 0xC0) { pos += 2; break; }
        pos += l + 1;
      }
      pos += 4;
    }

    uint32_t minTtl = 300;
    bool found = false;
    for (uint16_t a = 0; a < an && pos < len; a++) {
      while (pos < len) {
        uint8_t l = buf[pos];
        if (l == 0) { pos++; break; }
        if ((l & 0xC0) == 0xC0) { pos += 2; break; }
        pos += l + 1;
      }
      if (pos + 10 > len) break;
      uint32_t ttl = ((uint32_t)buf[pos + 4] << 24) |
                     ((uint32_t)buf[pos + 5] << 16) |
                     ((uint32_t)buf[pos + 6] << 8) |
                     (uint32_t)buf[pos + 7];
      uint16_t rdlen = ((uint16_t)buf[pos + 8] << 8) | buf[pos + 9];
      if (!found || ttl < minTtl) { minTtl = ttl; found = true; }
      pos += 10 + rdlen;
    }
    if (!found) return 60;
    if (minTtl < 30) minTtl = 30;
    if (minTtl > 1800) minTtl = 1800;
    return minTtl;
  }

  void storeInCache(const char *domain, uint16_t qtype, const uint8_t *resp, int len) {
    if (!gConfig.cacheEnabled || len <= 12 || len > DNS_CACHE_MAX_LEN) return;
    uint8_t rcode = resp[3] & 0x0F;
    uint16_t anCount = ((uint16_t)resp[6] << 8) | resp[7];
    if (rcode != 0 || anCount == 0) return;

    uint64_t key = makeCacheKey(domain, qtype);
    uint32_t now = millis();
    uint32_t ttlSec = extractMinTtl(resp, len);

    int target = 0;
    uint32_t oldestUse = UINT32_MAX;
    for (int i = 0; i < DNS_CACHE_SLOTS; i++) {
      if (cache[i].valid && cache[i].key == key) { target = i; break; }
      if (!cache[i].valid || (int32_t)(cache[i].expiresMs - now) <= 0) { target = i; break; }
      if (cache[i].lastUsedMs < oldestUse) { oldestUse = cache[i].lastUsedMs; target = i; }
    }
    cache[target].valid = true;
    cache[target].key = key;
    cache[target].expiresMs = now + (ttlSec * 1000UL);
    cache[target].lastUsedMs = now;
    cache[target].len = (uint16_t)len;
    memcpy(cache[target].payload, resp, len);
  }

  // Parental Control DNS Rewrites: YouTube Restricted Mode & SafeSearch
  bool getSafeRedirectIp(const char *domain, IPAddress &outIp) const {
    if (gConfig.youtubeRestrictMode > 0) {
      if (strcmp(domain, "www.youtube.com") == 0 ||
          strcmp(domain, "m.youtube.com") == 0 ||
          strcmp(domain, "youtubei.googleapis.com") == 0 ||
          strcmp(domain, "youtube.googleapis.com") == 0 ||
          strcmp(domain, "www.youtube-nocookie.com") == 0) {
        outIp = (gConfig.youtubeRestrictMode == 2) ? IPAddress(216, 239, 38, 120) : IPAddress(216, 239, 38, 119);
        return true;
      }
    }
    if (gConfig.safeSearchEnabled) {
      if (strcmp(domain, "www.google.com") == 0 ||
          strcmp(domain, "google.com") == 0 ||
          strcmp(domain, "www.google.com.br") == 0 ||
          strcmp(domain, "google.com.br") == 0) {
        outIp = IPAddress(216, 239, 38, 120);
        return true;
      }
      if (strcmp(domain, "www.bing.com") == 0 || strcmp(domain, "bing.com") == 0) {
        outIp = IPAddress(204, 79, 197, 220);
        return true;
      }
    }
    return false;
  }

  void sendSafeRedirectReply(const IPAddress &cip, uint16_t cport, int qEndOffset,
                             uint16_t qtype, const IPAddress &targetIp) {
    pktBuf[2] = 0x81; pktBuf[3] = 0x80;
    pktBuf[4] = 0x00; pktBuf[5] = 0x01;
    pktBuf[8] = 0x00; pktBuf[9] = 0x00;
    pktBuf[10] = 0x00; pktBuf[11] = 0x00;

    int respLen = qEndOffset;
    if (qtype == 1 && respLen + 16 <= DNS_MAX_PACKET) {
      pktBuf[6] = 0x00; pktBuf[7] = 0x01;
      pktBuf[respLen++] = 0xC0; pktBuf[respLen++] = 0x0C;
      pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x01;
      pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x01;
      pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x00;
      pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x3C;
      pktBuf[respLen++] = 0x00; pktBuf[respLen++] = 0x04;
      pktBuf[respLen++] = targetIp[0]; pktBuf[respLen++] = targetIp[1];
      pktBuf[respLen++] = targetIp[2]; pktBuf[respLen++] = targetIp[3];
    } else {
      pktBuf[6] = 0x00; pktBuf[7] = 0x00;
    }

    clientUdp.beginPacket(cip, cport);
    clientUdp.write(pktBuf, respLen);
    clientUdp.endPacket();
  }

  static bool appendWireName(uint8_t *out, size_t capacity, size_t &pos, const char *name) {
    if (!name) return false;
    size_t total = strlen(name);
    if (total > DNS_REWRITE_NAME_MAX) return false;
    if (total == 0) return pos < capacity ? (out[pos++] = 0, true) : false;
    size_t start = 0;
    while (start < total) {
      size_t end = start;
      while (end < total && name[end] != '.') ++end;
      size_t labelLen = end - start;
      if (!labelLen || labelLen > 63 || pos + labelLen + 1 >= capacity) return false;
      out[pos++] = (uint8_t)labelLen;
      memcpy(out + pos, name + start, labelLen);
      pos += labelLen;
      start = end + 1;
    }
    if (pos >= capacity) return false;
    out[pos++] = 0;
    return true;
  }

  static bool decodeWireName(const uint8_t *packet, size_t length, size_t offset,
                             char *out, size_t outSize, size_t &consumed) {
    if (!packet || !out || outSize == 0 || offset >= length) return false;
    size_t pos = offset, outPos = 0, resume = 0;
    uint8_t jumps = 0;
    bool jumped = false;
    while (pos < length) {
      uint8_t label = packet[pos++];
      if (label == 0) {
        if (!jumped) resume = pos;
        out[outPos] = '\0';
        consumed = resume;
        return true;
      }
      if ((label & 0xC0) == 0xC0) {
        if (pos >= length || ++jumps > 16) return false;
        uint16_t ptr = (uint16_t)(((label & 0x3F) << 8) | packet[pos++]);
        if (ptr >= length || ptr == offset) return false;
        if (!jumped) resume = pos;
        jumped = true;
        pos = ptr;
        continue;
      }
      if ((label & 0xC0) || label > 63 || pos + label > length) return false;
      if (outPos && outPos + 1 >= outSize) return false;
      if (outPos) out[outPos++] = '.';
      if (outPos + label >= outSize) return false;
      for (uint8_t i = 0; i < label; ++i) {
        char c = (char)packet[pos++];
        if (c >= 'A' && c <= 'Z') c = (char)(c + 32);
        out[outPos++] = c;
      }
    }
    return false;
  }

  static bool appendRewriteRecord(uint8_t *out, size_t capacity, size_t &pos,
                                  const char *owner, uint16_t type, const char *target) {
    if (!appendWireName(out, capacity, pos, owner) || pos + 10 >= capacity) return false;
    out[pos++] = (uint8_t)(type >> 8); out[pos++] = (uint8_t)type;
    out[pos++] = 0; out[pos++] = 1; // IN
    out[pos++] = 0; out[pos++] = 0; out[pos++] = 0; out[pos++] = 30;
    size_t rdlenOffset = pos; pos += 2;
    size_t rdataOffset = pos;
    if (type == DNS_REWRITE_CNAME) {
      if (!appendWireName(out, capacity, pos, target)) return false;
    } else {
      IPAddress ip;
      if (!ip.fromString(target)) return false;
      uint16_t need = type == DNS_REWRITE_A ? 4 : 16;
      if (ip.type() != (type == DNS_REWRITE_A ? IPv4 : IPv6) || pos + need > capacity) return false;
      for (uint16_t i = 0; i < need; ++i) out[pos++] = ip[i];
    }
    uint16_t rdlen = (uint16_t)(pos - rdataOffset);
    out[rdlenOffset] = (uint8_t)(rdlen >> 8); out[rdlenOffset + 1] = (uint8_t)rdlen;
    return true;
  }

  void setRewriteHeader(uint8_t *packet, uint16_t id, uint16_t answerCount, uint8_t rcode = 0) const {
    packet[0] = (uint8_t)(id >> 8); packet[1] = (uint8_t)id;
    uint8_t queryFlags1 = pktBuf[2], queryFlags2 = pktBuf[3];
    packet[2] = (uint8_t)(0x80 | (queryFlags1 & 0x01)); // QR + RD; AA=0, TC=0
    packet[3] = (uint8_t)(0x80 | (queryFlags2 & 0x10) | (rcode & 0x0F)); // RA + CD; AD=0
    packet[4] = 0; packet[5] = 1;
    packet[6] = (uint8_t)(answerCount >> 8); packet[7] = (uint8_t)answerCount;
    packet[8] = 0; packet[9] = 0;
    packet[10] = 0; packet[11] = 0; // Local and composed replies omit OPT/additional data.
  }

  void sendRewriteNoData(const IPAddress &client, uint16_t port, int questionEnd) {
    uint16_t id = (uint16_t)(((uint16_t)pktBuf[0] << 8) | pktBuf[1]);
    setRewriteHeader(pktBuf, id, 0);
    if (questionEnd < 12 || questionEnd > DNS_MAX_PACKET) return;
    clientUdp.beginPacket(client, port); clientUdp.write(pktBuf, questionEnd); clientUdp.endPacket();
  }

  void sendRewriteFailure(const IPAddress &client, uint16_t port, int questionEnd, uint8_t rcode) {
    if (questionEnd < 12 || questionEnd > DNS_MAX_PACKET) return;
    uint16_t id = (uint16_t)(((uint16_t)pktBuf[0] << 8) | pktBuf[1]);
    setRewriteHeader(pktBuf, id, 0, rcode);
    clientUdp.beginPacket(client, port); clientUdp.write(pktBuf, questionEnd); clientUdp.endPacket();
  }

  bool validateRewriteQuestion(const uint8_t *query, int len, int questionEnd) const {
    if (len < 12 || len > DNS_MAX_PACKET || questionEnd < 16 || questionEnd > len) return false;
    if ((query[2] & 0x80) || (query[2] & 0x78) || (query[3] & 0x40) ||
        ((uint16_t)query[4] << 8 | query[5]) != 1 ||
        query[6] || query[7] || query[8] || query[9]) return false;
    uint16_t additional = (uint16_t)(((uint16_t)query[10] << 8) | query[11]);
    if (additional == 0) return questionEnd == len;
    if (additional != 1 || questionEnd + 11 > len || query[questionEnd] != 0 ||
        query[questionEnd + 1] != 0 || query[questionEnd + 2] != 41) return false;
    uint16_t rdlen = (uint16_t)(((uint16_t)query[questionEnd + 9] << 8) | query[questionEnd + 10]);
    size_t optEnd = (size_t)questionEnd + 11U + rdlen;
    if (optEnd != (size_t)len) return false;
    size_t option = (size_t)questionEnd + 11U;
    while (option < optEnd) {
      if (optEnd - option < 4) return false;
      uint16_t optionLen = (uint16_t)(((uint16_t)query[option + 2] << 8) | query[option + 3]);
      option += 4;
      if (optionLen > optEnd - option) return false;
      option += optionLen;
    }
    return option == optEnd;
  }

  int buildRewriteUpstreamQuery(const uint8_t *original, int originalLen, int questionEnd,
                                const char *target, uint16_t qtype, uint8_t *out, size_t capacity) const {
    if (!validateRewriteQuestion(original, originalLen, questionEnd) || capacity < 12) return -1;
    memcpy(out, original, 12);
    out[2] &= 0x01; out[3] &= 0x10; // Query flags only; clear response and rcode flags.
    out[4] = 0; out[5] = 1; out[6] = 0; out[7] = 0; out[8] = 0; out[9] = 0;
    uint16_t ar = (uint16_t)(((uint16_t)original[10] << 8) | original[11]);
    out[10] = 0; out[11] = ar ? 1 : 0;
    size_t pos = 12;
    if (!appendWireName(out, capacity, pos, target) || pos + 4 > capacity) return -1;
    out[pos++] = (uint8_t)(qtype >> 8); out[pos++] = (uint8_t)qtype;
    out[pos++] = original[questionEnd - 2]; out[pos++] = original[questionEnd - 1];
    if (ar) {
      size_t extra = (size_t)originalLen - questionEnd;
      if (pos + extra > capacity) return -1;
      memcpy(out + pos, original + questionEnd, extra);
      pos += extra;
    }
    return (int)pos;
  }

  bool composeRewriteUpstreamReply(const uint8_t *prefix, uint16_t prefixLen,
                                   const uint8_t *upstream, uint16_t upstreamLen,
                                   uint16_t clientId, uint16_t expectedQtype, const char *expectedDomain,
                                   uint8_t *out, uint16_t &outLen) const {
    if (!prefix || !upstream || prefixLen < 12 || upstreamLen < 12 || prefixLen > DNS_MAX_PACKET ||
        upstreamLen > DOH_MAX_PKT || (upstream[2] & 0x80) == 0 || (upstream[2] & 0x78) != 0 ||
        (((uint16_t)upstream[4] << 8) | upstream[5]) != 1) return false;
    memcpy(out, prefix, prefixLen);
    size_t pos = prefixLen;
    uint16_t count = (uint16_t)(((uint16_t)prefix[6] << 8) | prefix[7]);
    size_t upPos = 12, consumed = 0;
    char name[DNS_REWRITE_NAME_MAX + 1];
    if (!decodeWireName(upstream, upstreamLen, upPos, name, sizeof(name), consumed) || consumed + 4 > upstreamLen) return false;
    uint16_t upstreamQtype = (uint16_t)(((uint16_t)upstream[consumed] << 8) | upstream[consumed + 1]);
    uint16_t upstreamQclass = (uint16_t)(((uint16_t)upstream[consumed + 2] << 8) | upstream[consumed + 3]);
    if (upstreamQtype != expectedQtype || upstreamQclass != 1 || !expectedDomain || strcmp(name, expectedDomain)) return false;
    upPos = consumed + 4;
    uint16_t answerCount = (uint16_t)(((uint16_t)upstream[6] << 8) | upstream[7]);
    if (answerCount > 32) return false;
    uint8_t cnameCount = (uint8_t)min((uint16_t)8, count);
    char chainCurrent[DNS_REWRITE_NAME_MAX + 1];
    safeStrCopy(chainCurrent, expectedDomain, sizeof(chainCurrent));
    char seen[9][DNS_REWRITE_NAME_MAX + 1] = {};
    uint8_t seenCount = 1;
    safeStrCopy(seen[0], expectedDomain, sizeof(seen[0]));
    for (uint16_t i = 0; i < answerCount; ++i) {
      size_t ownerEnd = 0;
      if (!decodeWireName(upstream, upstreamLen, upPos, name, sizeof(name), ownerEnd) || ownerEnd + 10 > upstreamLen) return false;
      char owner[DNS_REWRITE_NAME_MAX + 1];
      safeStrCopy(owner, name, sizeof(owner));
      uint16_t type = (uint16_t)(((uint16_t)upstream[ownerEnd] << 8) | upstream[ownerEnd + 1]);
      uint16_t klass = (uint16_t)(((uint16_t)upstream[ownerEnd + 2] << 8) | upstream[ownerEnd + 3]);
      uint32_t ttl = ((uint32_t)upstream[ownerEnd + 4] << 24) | ((uint32_t)upstream[ownerEnd + 5] << 16) |
                     ((uint32_t)upstream[ownerEnd + 6] << 8) | upstream[ownerEnd + 7];
      uint16_t rdlen = (uint16_t)(((uint16_t)upstream[ownerEnd + 8] << 8) | upstream[ownerEnd + 9]);
      size_t rdata = ownerEnd + 10, end = rdata + rdlen;
      if (end > upstreamLen) return false;
      bool supported = klass == 1 && ((type == DNS_REWRITE_CNAME) ||
          (type == expectedQtype && type == DNS_REWRITE_A && rdlen == 4) ||
          (type == expectedQtype && type == DNS_REWRITE_AAAA && rdlen == 16));
      if (supported) {
        if (strcmp(owner, chainCurrent) != 0) return false;
        if (type == DNS_REWRITE_CNAME && cnameCount >= 8) return false;
        if (!appendWireName(out, DNS_MAX_PACKET, pos, owner) || pos + 10 > DNS_MAX_PACKET) return false;
        out[pos++] = (uint8_t)(type >> 8); out[pos++] = (uint8_t)type;
        out[pos++] = 0; out[pos++] = 1;
        out[pos++] = (uint8_t)(ttl >> 24); out[pos++] = (uint8_t)(ttl >> 16);
        out[pos++] = (uint8_t)(ttl >> 8); out[pos++] = (uint8_t)ttl;
        size_t rdlenOffset = pos; pos += 2; size_t rdataOut = pos;
        if (type == DNS_REWRITE_CNAME) {
          char cnameTarget[DNS_REWRITE_NAME_MAX + 1];
          size_t cnameEnd = 0;
          if (!decodeWireName(upstream, upstreamLen, rdata, cnameTarget, sizeof(cnameTarget), cnameEnd) || cnameEnd != end) return false;
          for (uint8_t j = 0; j < seenCount; ++j) if (!strcmp(seen[j], cnameTarget)) return false;
          if (seenCount >= 9 || !appendWireName(out, DNS_MAX_PACKET, pos, cnameTarget)) return false;
          safeStrCopy(chainCurrent, cnameTarget, sizeof(chainCurrent));
          safeStrCopy(seen[seenCount++], cnameTarget, sizeof(seen[0]));
          ++cnameCount;
        } else {
          if (pos + rdlen > DNS_MAX_PACKET) return false;
          memcpy(out + pos, upstream + rdata, rdlen); pos += rdlen;
        }
        uint16_t outRdlen = (uint16_t)(pos - rdataOut);
        out[rdlenOffset] = (uint8_t)(outRdlen >> 8); out[rdlenOffset + 1] = (uint8_t)outRdlen;
        if (count == UINT16_MAX) return false;
        ++count;
      }
      upPos = end;
    }
    outLen = (uint16_t)pos;
    out[0] = (uint8_t)(clientId >> 8); out[1] = (uint8_t)clientId;
    out[2] = (uint8_t)(0x80 | (prefix[2] & 0x01));
    out[3] = (uint8_t)(0x80 | (prefix[3] & 0x10) | (upstream[3] & 0x0F));
    out[6] = (uint8_t)(count >> 8); out[7] = (uint8_t)count;
    out[8] = out[9] = out[10] = out[11] = 0;
    return true;
  }

  void sendRewriteServFail(const uint8_t *prefix, uint16_t prefixLen,
                           const IPAddress &client, uint16_t port) {
    if (!prefix || prefixLen < 12) return;
    uint8_t reply[DNS_MAX_PACKET];
    size_t questionEnd = 12;
    while (questionEnd < prefixLen) {
      uint8_t label = prefix[questionEnd++];
      if (label == 0) break;
      if ((label & 0xC0) || label > 63 || questionEnd + label > prefixLen) return;
      questionEnd += label;
    }
    if (questionEnd + 5 > prefixLen) return;
    questionEnd += 5;
    memcpy(reply, prefix, questionEnd);
    uint16_t id = (uint16_t)(((uint16_t)prefix[0] << 8) | prefix[1]);
    // pktBuf still contains the original query on this path only in the synchronous sender;
    // preserve the question flags directly from the stored prefix.
    reply[0] = (uint8_t)(id >> 8); reply[1] = (uint8_t)id;
    reply[2] = (uint8_t)(0x80 | (prefix[2] & 0x01));
    reply[3] = (uint8_t)(0x80 | (prefix[3] & 0x10) | 2);
    reply[4] = 0; reply[5] = 1; reply[6] = reply[7] = reply[8] = reply[9] = reply[10] = reply[11] = 0;
    clientUdp.beginPacket(client, port); clientUdp.write(reply, questionEnd); clientUdp.endPacket();
  }

  bool forwardRewriteTarget(const char *originalDomain, const char *target, uint16_t qtype,
                            bool whitelisted, uint32_t startMs, const uint8_t *original,
                            int originalLen, int questionEnd, const uint8_t *prefix,
                            uint16_t prefixLen, const IPAddress &client, uint16_t clientPort,
                            uint16_t originalId) {
    uint8_t query[DNS_MAX_PACKET];
    int queryLen = buildRewriteUpstreamQuery(original, originalLen, questionEnd, target,
                                             qtype, query, sizeof(query));
    if (queryLen < 0) { sendRewriteFailure(client, clientPort, questionEnd, 1); return true; }
    if (gConfig.upstreamMode == 0 && !dohPausedForSync && gConfig.dohUrl1[0] != '\0' &&
        enqueueDohJob(client, clientPort, originalId, qtype, whitelisted, startMs,
                      originalDomain, query, queryLen, target, prefix, prefixLen)) return true;
    forwardQueryViaUdp(client, clientPort, originalId, qtype, whitelisted, startMs,
                       originalDomain, query, queryLen, target, prefix, prefixLen);
    return true;
  }

  bool tryHandleDnsRewrite(const IPAddress &client, uint16_t clientPort, uint16_t originalId,
                           const char *domain, uint16_t qtype, uint16_t qclass, int questionEnd,
                           int packetLen, bool whitelisted, uint32_t startMs) {
    char pattern[DNS_REWRITE_NAME_MAX + 1];
    uint8_t match = DNS_REWRITE_EXACT;
    if (qclass != 1 || !gDnsRewrites.bestPattern(domain, pattern, sizeof(pattern), match)) return false;
    if (!validateRewriteQuestion(pktBuf, packetLen, questionEnd)) {
      sendRewriteFailure(client, clientPort, questionEnd, 1);
      return true;
    }

    uint8_t prefix[DNS_MAX_PACKET];
    memcpy(prefix, pktBuf, questionEnd);
    prefix[2] = (uint8_t)(0x80 | (pktBuf[2] & 0x01));
    prefix[3] = (uint8_t)(0x80 | (pktBuf[3] & 0x10));
    prefix[4] = 0; prefix[5] = 1; prefix[6] = prefix[7] = prefix[8] = prefix[9] = prefix[10] = prefix[11] = 0;
    size_t pos = questionEnd;
    uint16_t answerCount = 0;
    char current[DNS_REWRITE_NAME_MAX + 1];
    safeStrCopy(current, domain, sizeof(current));
    char seen[9][DNS_REWRITE_NAME_MAX + 1] = {};
    uint8_t depth = 0;
    uint8_t cnameCount = 0;

    while (true) {
      for (uint8_t i = 0; i < depth; ++i) if (!strcmp(seen[i], current)) {
        sendRewriteServFail(prefix, (uint16_t)pos, client, clientPort); return true;
      }
      if (depth >= 9) { sendRewriteServFail(prefix, (uint16_t)pos, client, clientPort); return true; }
      safeStrCopy(seen[depth++], current, sizeof(seen[0]));

      char selected[DNS_REWRITE_NAME_MAX + 1];
      uint8_t selectedMatch = DNS_REWRITE_EXACT;
      if (!gDnsRewrites.bestPattern(current, selected, sizeof(selected), selectedMatch)) {
        if (answerCount == 0) return false;
        if (qtype == 5) {
          setRewriteHeader(prefix, originalId, answerCount);
          clientUdp.beginPacket(client, clientPort); clientUdp.write(prefix, pos); clientUdp.endPacket();
          gStats.recordQuery(domain, client, qtype, QS_ALLOWED, (uint16_t)(millis() - startMs));
          return true;
        }
        // The prefix already contains local CNAME answers. Store their count in
        // its header so the upstream composer can add, rather than replace, them.
        setRewriteHeader(prefix, originalId, answerCount);
        return forwardRewriteTarget(domain, current, qtype, whitelisted, startMs, pktBuf,
                                    packetLen, questionEnd, prefix, (uint16_t)pos,
                                    client, clientPort, originalId);
      }

      const DnsRewriteRecord *a = gDnsRewrites.recordFor(selected, selectedMatch, DNS_REWRITE_A);
      const DnsRewriteRecord *aaaa = gDnsRewrites.recordFor(selected, selectedMatch, DNS_REWRITE_AAAA);
      const DnsRewriteRecord *cname = gDnsRewrites.recordFor(selected, selectedMatch, DNS_REWRITE_CNAME);
      if (cname) {
        if (cnameCount >= 8) { sendRewriteServFail(prefix, (uint16_t)pos, client, clientPort); return true; }
        if (!appendRewriteRecord(prefix, sizeof(prefix), pos, current, DNS_REWRITE_CNAME, cname->target)) {
          sendRewriteServFail(prefix, (uint16_t)pos, client, clientPort); return true;
        }
        ++answerCount;
        ++cnameCount;
        safeStrCopy(current, cname->target, sizeof(current));
        if (qtype == 5) {
          char nextPattern[DNS_REWRITE_NAME_MAX + 1]; uint8_t nextMatch;
          if (!gDnsRewrites.bestPattern(current, nextPattern, sizeof(nextPattern), nextMatch)) {
            setRewriteHeader(prefix, originalId, answerCount);
            clientUdp.beginPacket(client, clientPort); clientUdp.write(prefix, pos); clientUdp.endPacket();
            gStats.recordQuery(domain, client, qtype, QS_ALLOWED, (uint16_t)(millis() - startMs));
            return true;
          }
        }
        continue;
      }

      const DnsRewriteRecord *address = qtype == 1 ? a : qtype == 28 ? aaaa : nullptr;
      if (address) {
        if (!appendRewriteRecord(prefix, sizeof(prefix), pos, current, qtype, address->target)) {
          sendRewriteServFail(prefix, (uint16_t)pos, client, clientPort); return true;
        }
        ++answerCount;
        setRewriteHeader(prefix, originalId, answerCount);
        clientUdp.beginPacket(client, clientPort); clientUdp.write(prefix, pos); clientUdp.endPacket();
        gStats.recordQuery(domain, client, qtype, QS_ALLOWED, (uint16_t)(millis() - startMs));
        return true;
      }
      if (a || aaaa || qtype == 5 || qtype != 1 && qtype != 28) {
        if (answerCount) {
          setRewriteHeader(prefix, originalId, answerCount);
          clientUdp.beginPacket(client, clientPort); clientUdp.write(prefix, pos); clientUdp.endPacket();
        } else sendRewriteNoData(client, clientPort, questionEnd);
        gStats.recordQuery(domain, client, qtype, QS_ALLOWED, (uint16_t)(millis() - startMs));
        return true;
      }
      // A corresponding address rewrite exists only for the other family: NODATA is local.
      if (answerCount) {
        setRewriteHeader(prefix, originalId, answerCount);
        clientUdp.beginPacket(client, clientPort); clientUdp.write(prefix, pos); clientUdp.endPacket();
      } else sendRewriteNoData(client, clientPort, questionEnd);
      gStats.recordQuery(domain, client, qtype, QS_ALLOWED, (uint16_t)(millis() - startMs));
      return true;
    }
  }

  void forwardQueryViaUdp(const IPAddress &cip, uint16_t cport, uint16_t origTxId, uint16_t qtype,
                          bool whitelisted, uint32_t startMs, const char *domain,
                          const uint8_t *rawQuery, int len, const char *cacheDomain = nullptr,
                          const uint8_t *rewritePrefix = nullptr, uint16_t rewritePrefixLen = 0) {
    if (len < 12 || len > DNS_MAX_PACKET) return;
    int slot = allocatePendingSlot();
    DnsPendingSlot &s = pending[slot];
    s.active = true;
    s.whitelisted = whitelisted;
    s.retriedSecondary = false;
    s.clientIp = cip;
    s.clientPort = cport;
    s.origTxId = origTxId;
    s.upstreamTxId = ++nextTxId;
    if (s.upstreamTxId == 0) s.upstreamTxId = ++nextTxId;
    s.qtype = qtype;
    s.startMs = startMs;
    safeStrCopy(s.domain, domain, sizeof(s.domain));
    safeStrCopy(s.cacheDomain, cacheDomain ? cacheDomain : domain, sizeof(s.cacheDomain));
    s.hasRewritePrefix = rewritePrefix && rewritePrefixLen > 0 && rewritePrefixLen <= DNS_MAX_PACKET;
    s.rewritePrefixLen = s.hasRewritePrefix ? rewritePrefixLen : 0;
    if (s.hasRewritePrefix) memcpy(s.rewritePrefix, rewritePrefix, s.rewritePrefixLen);

    if (len <= (int)sizeof(s.queryCopy)) {
      memcpy(s.queryCopy, rawQuery, len);
      s.queryLen = (uint16_t)len;
    } else {
      s.queryLen = 0;
    }

    uint8_t outBuf[DNS_MAX_PACKET];
    memcpy(outBuf, rawQuery, len);
    outBuf[0] = (uint8_t)(s.upstreamTxId >> 8);
    outBuf[1] = (uint8_t)(s.upstreamTxId & 0xFF);

    IPAddress up1;
    if (!up1.fromString(gConfig.upstream1) || up1 == WiFi.localIP()) up1 = IPAddress(1, 1, 1, 1);
    upstreamUdp.beginPacket(up1, 53);
    upstreamUdp.write(outBuf, len);
    upstreamUdp.endPacket();
  }

  void handleClientPacket(int pktLen) {
    if (pktLen > DNS_MAX_PACKET) pktLen = DNS_MAX_PACKET;
    int len = clientUdp.read(pktBuf, pktLen);
    if (len < 12) return;
    if (pktBuf[2] & 0x80) return;

    IPAddress cip = clientUdp.remoteIP();
    uint16_t cport = clientUdp.remotePort();

    // Cybersecurity: reject non-LAN source IPs (prevents DNS amplification abuse)
    if (cip.type() == IPv6) {
      if (captivePortalMode) {
        gIPv6Diagnostics.recordDnsIPv6(cip, true, true);
      } else {
        const bool accepted = isPrivateLanIp(cip);
        gIPv6Diagnostics.recordDnsIPv6(cip, accepted);
        if (!accepted) return;
      }
    } else if (!captivePortalMode && !isPrivateLanIp(cip)) {
      return;
    }

    uint16_t origTxId = ((uint16_t)pktBuf[0] << 8) | pktBuf[1];

    char domain[128];
    uint16_t qtype = 0, qclass = 0;
    int qEndOffset = 0;
    if (!parseQuestion(pktBuf, len, domain, sizeof(domain), qtype, qclass, qEndOffset)) {
      return;
    }

    if (captivePortalMode) {
      sendCaptiveReply(cip, cport, qEndOffset, qtype);
      return;
    }

    uint32_t t0 = millis();
    char localFqdn[48];
    snprintf(localFqdn, sizeof(localFqdn), "%s.local", gConfig.hostname);
    if (strcmp(domain, localFqdn) == 0 || strcmp(domain, gConfig.hostname) == 0) {
      IPAddress saved = captiveIp;
      captiveIp = WiFi.localIP();
      sendCaptiveReply(cip, cport, qEndOffset, qtype);
      captiveIp = saved;
      gStats.recordQuery(domain, cip, qtype, QS_ALLOWED, (uint16_t)(millis() - t0));
      return;
    }

    // Only filter when protection is active (when paused/off, pass straight through!)
    uint8_t matchResult = QS_ALLOWED;
    bool protActive = isProtectionActiveNow();
    if (protActive) {
      matchResult = gHashEngine.checkDomain(domain);
    }

    if (isBlockedStatus(matchResult)) {
      sendBlockedReply(cip, cport, qEndOffset, qtype);
      blockedPulseFlag = true;
      uint16_t lat = (uint16_t)min((uint32_t)65535UL, millis() - t0);
      recordLatency(DNS_LATENCY_BLOCKED, lat);
      gStats.recordQuery(domain, cip, qtype, matchResult, lat);
      return;
    }

    if (protActive && matchResult != QS_WHITELISTED) {
      IPAddress safeIp;
      if (getSafeRedirectIp(domain, safeIp)) {
        sendSafeRedirectReply(cip, cport, qEndOffset, qtype, safeIp);
        uint16_t lat = (uint16_t)min((uint32_t)65535UL, millis() - t0);
        recordLatency(DNS_LATENCY_BLOCKED, lat);
        gStats.recordQuery(domain, cip, qtype, QS_SAFE_REDIRECT, lat);
        return;
      }
    }

    // Rewrites are below the existing block and parental policy, but ahead of
    // cache/upstream. They remain active while general protection is paused.
    if (tryHandleDnsRewrite(cip, cport, origTxId, domain, qtype, qclass, qEndOffset,
                            len, matchResult == QS_WHITELISTED, t0)) return;

    if (tryServeFromCache(domain, qtype, origTxId, cip, cport)) {
      uint16_t lat = (uint16_t)min((uint32_t)65535UL, millis() - t0);
      recordLatency(DNS_LATENCY_CACHE, lat);
      gStats.recordQuery(domain, cip, qtype, QS_CACHED, lat);
      return;
    }

    // Encrypted DoH (with automatic overflow to fast UDP during bursts or pause!)
    if (gConfig.upstreamMode == 0 && !dohPausedForSync && gConfig.dohUrl1[0] != '\0') {
      if (enqueueDohJob(cip, cport, origTxId, qtype, (matchResult == QS_WHITELISTED),
                        t0, domain, pktBuf, len)) {
        return;
      }
    }

    forwardQueryViaUdp(cip, cport, origTxId, qtype, (matchResult == QS_WHITELISTED),
                       t0, domain, pktBuf, len);
  }

  void handleUpstreamPacket(int pktLen) {
    if (pktLen > DNS_MAX_PACKET) pktLen = DNS_MAX_PACKET;
    int len = upstreamUdp.read(pktBuf, pktLen);
    if (len < 12) return;

    uint16_t upTxId = ((uint16_t)pktBuf[0] << 8) | pktBuf[1];
    for (int i = 0; i < DNS_PENDING_SLOTS; i++) {
      if (pending[i].active && pending[i].upstreamTxId == upTxId) {
        DnsPendingSlot &s = pending[i];
        storeInCache(s.cacheDomain, s.qtype, pktBuf, len);
        uint8_t rewrittenReply[DNS_MAX_PACKET];
        const uint8_t *reply = pktBuf;
        uint16_t replyLen = (uint16_t)len;
        if (s.hasRewritePrefix) {
          if (!composeRewriteUpstreamReply(s.rewritePrefix, s.rewritePrefixLen, pktBuf, len,
                                           s.origTxId, s.qtype, s.cacheDomain, rewrittenReply, replyLen)) {
            sendRewriteServFail(s.rewritePrefix, s.rewritePrefixLen, s.clientIp, s.clientPort);
            s.active = false;
            return;
          }
          reply = rewrittenReply;
        } else {
          pktBuf[0] = (uint8_t)(s.origTxId >> 8);
          pktBuf[1] = (uint8_t)(s.origTxId & 0xFF);
        }
        clientUdp.beginPacket(s.clientIp, s.clientPort);
        clientUdp.write(reply, replyLen);
        clientUdp.endPacket();

        uint16_t lat = (uint16_t)min((uint32_t)65535UL, millis() - s.startMs);
        recordLatency(DNS_LATENCY_UDP, lat);
        gStats.recordQuery(s.domain, s.clientIp, s.qtype,
                           s.whitelisted ? QS_WHITELISTED : QS_ALLOWED, lat);
        s.active = false;
        return;
      }
    }
  }

  void sweepPendingSlots() {
    uint32_t now = millis();
    IPAddress up2;
    bool hasUp2 = up2.fromString(gConfig.upstream2) && up2 != WiFi.localIP();
    if (!hasUp2) { up2 = IPAddress(9, 9, 9, 9); hasUp2 = true; }

    for (int i = 0; i < DNS_PENDING_SLOTS; i++) {
      if (!pending[i].active) continue;
      uint32_t elapsed = now - pending[i].startMs;
      if (elapsed >= DNS_TIMEOUT_MS) {
        if (pending[i].hasRewritePrefix)
          sendRewriteServFail(pending[i].rewritePrefix, pending[i].rewritePrefixLen,
                              pending[i].clientIp, pending[i].clientPort);
        pending[i].active = false;
      } else if (elapsed >= DNS_RETRY_MS && !pending[i].retriedSecondary && pending[i].queryLen > 12) {
        pending[i].retriedSecondary = true;
        uint8_t retryBuf[DNS_MAX_PACKET];
        memcpy(retryBuf, pending[i].queryCopy, pending[i].queryLen);
        retryBuf[0] = (uint8_t)(pending[i].upstreamTxId >> 8);
        retryBuf[1] = (uint8_t)(pending[i].upstreamTxId & 0xFF);
        upstreamUdp.beginPacket(up2, 53);
        upstreamUdp.write(retryBuf, pending[i].queryLen);
        upstreamUdp.endPacket();
      }
    }
  }

  int allocatePendingSlot() {
    int oldestIdx = 0;
    uint32_t oldestTime = UINT32_MAX;
    for (int i = 0; i < DNS_PENDING_SLOTS; i++) {
      if (!pending[i].active) return i;
      if (pending[i].startMs < oldestTime) { oldestTime = pending[i].startMs; oldestIdx = i; }
    }
    return oldestIdx;
  }
};

extern AdBlockDnsServer gDnsServer;

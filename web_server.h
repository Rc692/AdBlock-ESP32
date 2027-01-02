#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <algorithm>
#if defined(ADBLOCK_ESP32_ENABLE_OTA)
#include <Update.h>
#endif
#include "config.h"
#include "stats.h"
#include "hash_engine.h"
#include "dns_server.h"
#include "logo_assets.h"
#include "logo_login_assets.h"
#include "web_ui.h"
#include "web_ui_css.h"
#include "web_ui_js.h"
#include "web_ui_theme.h"

extern WebServer gWebServer;
extern bool gApSetupMode;
extern bool gPendingFinishSetup;
extern uint32_t gPendingFinishMs;
extern bool gPendingReboot;
extern uint32_t gPendingRebootMs;
extern void enforceSafeOutboundDns();

// Cybersecurity: Login brute-force rate limiter (5 failures -> 60s cooldown)
static uint8_t gLoginFailures = 0;
static uint32_t gLoginLockUntilMs = 0;
#if defined(ADBLOCK_ESP32_ENABLE_OTA)
static bool gOtaUploadAuthorized = false;
static bool gOtaUploadStarted = false;
static bool gOtaUploadSucceeded = false;
static size_t gOtaUploadBytes = 0;
static size_t gOtaUploadExpected = 0;
static char gOtaUploadError[128] = {0};
#endif

inline void addSecurityHeaders() {
  gWebServer.sendHeader("X-Frame-Options", "DENY");
  gWebServer.sendHeader("X-Content-Type-Options", "nosniff");
  gWebServer.sendHeader("Referrer-Policy", "no-referrer");
}

// Cybersecurity: CSRF protection via custom header required on all POST API calls
inline bool requireCsrfHeader() {
  if (!gWebServer.hasHeader("X-Requested-With") ||
      gWebServer.header("X-Requested-With") != "AdBlock-ESP32") {
    addSecurityHeaders();
    gWebServer.send(403, "application/json", "{\"ok\":false,\"error\":\"Requisicao bloqueada (protecao CSRF)\"}");
    return false;
  }
  return true;
}

inline String extractSessionCookie() {
  if (!gWebServer.hasHeader("Cookie")) return "";
  String cookie = gWebServer.header("Cookie");
  int idx = cookie.indexOf("sid=");
  if (idx < 0) return "";
  int start = idx + 4;
  int end = cookie.indexOf(';', start);
  String tok = (end < 0) ? cookie.substring(start) : cookie.substring(start, end);
  tok.trim();
  return tok;
}

inline bool isAuthenticatedRequest() {
  return isSessionValid(extractSessionCookie());
}

inline bool requireAuth(bool checkCsrf = false) {
  if (checkCsrf && !requireCsrfHeader()) return false;
  if (!isAuthenticatedRequest()) {
    addSecurityHeaders();
    gWebServer.send(401, "application/json", "{\"ok\":false,\"error\":\"Nao autorizado\"}");
    return false;
  }
  return true;
}

inline void sendJsonOk(const String &extraFields = "") {
  addSecurityHeaders();
  String out = "{\"ok\":true";
  if (extraFields.length() > 0) { out += ","; out += extraFields; }
  out += "}";
  gWebServer.send(200, "application/json", out);
}

inline void sendJsonErr(int code, const char *msg) {
  addSecurityHeaders();
  String out = "{\"ok\":false,\"error\":\"";
  appendJsonEscaped(out, msg);
  out += "\"}";
  gWebServer.send(code, "application/json", out);
}

inline String ipToStr(uint32_t raw) {
  IPAddress ip(raw);
  return ip.toString();
}

// ============================================================================
// Static & Logo Handlers
// ============================================================================
inline void handleRoot() {
  addSecurityHeaders();
  gWebServer.sendHeader("Cache-Control", "no-cache");
  gWebServer.send_P(200, "text/html; charset=utf-8", WEB_UI_HTML);
}

inline void handleUiCss() {
  addSecurityHeaders();
  gWebServer.sendHeader("Cache-Control", "no-cache, must-revalidate");
  gWebServer.send_P(200, "text/css; charset=utf-8", WEB_UI_CSS);
}

inline void handleUiTheme() {
  addSecurityHeaders();
  gWebServer.sendHeader("Cache-Control", "no-cache, must-revalidate");
  gWebServer.send_P(200, "text/css; charset=utf-8", WEB_UI_THEME_CSS);
}

inline void handleUiJs() {
  addSecurityHeaders();
  gWebServer.sendHeader("Cache-Control", "no-cache, must-revalidate");
  gWebServer.send_P(200, "application/javascript; charset=utf-8", WEB_UI_JS);
}

inline void handleLogoFull() {
  addSecurityHeaders();
  gWebServer.sendHeader("Cache-Control", "no-cache, must-revalidate");
  gWebServer.send_P(200, "image/png", (const char *)LOGO_FULL_PNG, LOGO_FULL_PNG_LEN);
}

inline void handleLoginLogo() {
  addSecurityHeaders();
  gWebServer.sendHeader("Cache-Control", "no-cache, must-revalidate");
  gWebServer.send_P(200, "image/png", (const char *)LOGO_LOGIN_PNG, LOGO_LOGIN_PNG_LEN);
}

inline void handleLogoIcon() {
  addSecurityHeaders();
  gWebServer.sendHeader("Cache-Control", "no-cache, must-revalidate");
  gWebServer.send_P(200, "image/png", (const char *)LOGO_ICON_PNG, LOGO_ICON_PNG_LEN);
}

// ============================================================================
// Auth & Setup Handlers
// ============================================================================
inline void handleApiStatus() {
  addSecurityHeaders();
  String ipStr = (WiFi.status() == WL_CONNECTED) ? WiFi.localIP().toString() : WiFi.softAPIP().toString();
  String out = "{";
  out += "\"firmwareVersion\":\"" ADBLOCK_FIRMWARE_VERSION "\",";
  out += "\"accountCreated\":" + String(gConfig.accountCreated ? "true" : "false") + ",";
  out += "\"wifiConfigured\":" + String(gConfig.wifiConfigured ? "true" : "false") + ",";
  out += "\"apMode\":" + String(gApSetupMode ? "true" : "false") + ",";
#if defined(ADBLOCK_ESP32_ENABLE_OTA)
  out += "\"otaSupported\":true,";
#else
  out += "\"otaSupported\":false,";
#endif
  out += "\"authenticated\":" + String(isAuthenticatedRequest() ? "true" : "false") + ",";
  out += "\"ip\":\"" + ipStr + "\",";
  out += "\"resetReason\":" + String((int)esp_reset_reason()) + ",";
  out += "\"uptimeSec\":" + String(millis() / 1000UL) + ",";
  out += "\"syncRunning\":" + String(gHashEngine.sync.running ? "true" : "false") + ",";
  out += "\"totalHashes\":" + String(gHashEngine.totalHashes) + ",";
  out += "\"hostname\":\""; appendJsonEscaped(out, gConfig.hostname); out += "\"}";
  gWebServer.send(200, "application/json", out);
}

inline void handleSetupAccount() {
  if (!requireCsrfHeader()) return;
  if (gConfig.accountCreated) { sendJsonErr(403, "Conta ja foi criada"); return; }
  String u = gWebServer.arg("user");
  String p = gWebServer.arg("pass");
  u.trim();
  if (u.length() < 3 || u.length() > 30) { sendJsonErr(400, "Usuario deve ter entre 3 e 30 caracteres"); return; }
  if (p.length() < 4 || p.length() > 64) { sendJsonErr(400, "Senha deve ter entre 4 e 64 caracteres"); return; }

  setAdminCredentials(u.c_str(), p.c_str());
  if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar configuracao"); return; }

  String tok = createSessionToken();
  gWebServer.sendHeader("Set-Cookie", "sid=" + tok + "; Path=/; HttpOnly; SameSite=Strict; Max-Age=86400");
  sendJsonOk();
}

inline void handleLogin() {
  if (!requireCsrfHeader()) return;
  uint32_t now = millis();
  if (gLoginLockUntilMs > 0 && (int32_t)(gLoginLockUntilMs - now) > 0) {
    uint32_t rem = (gLoginLockUntilMs - now + 999) / 1000;
    char msg[80];
    snprintf(msg, sizeof(msg), "Muitas tentativas. Aguarde %lus para tentar novamente.", (unsigned long)rem);
    sendJsonErr(429, msg);
    return;
  }

  String u = gWebServer.arg("user");
  String p = gWebServer.arg("pass");
  u.trim();
  if (!verifyPassword(u.c_str(), p.c_str())) {
    gLoginFailures++;
    if (gLoginFailures >= 5) {
      gLoginLockUntilMs = now + 60000UL;
      gLoginFailures = 0;
      sendJsonErr(429, "5 tentativas incorretas. Login bloqueado por 60 segundos.");
      return;
    }
    sendJsonErr(200, "Usuario ou senha invalidos");
    return;
  }

  gLoginFailures = 0;
  gLoginLockUntilMs = 0;
  String tok = createSessionToken();
  gWebServer.sendHeader("Set-Cookie", "sid=" + tok + "; Path=/; HttpOnly; SameSite=Strict; Max-Age=86400");
  sendJsonOk();
}

inline void handleLogout() {
  if (!requireCsrfHeader()) return;
  invalidateSession(extractSessionCookie());
  gWebServer.sendHeader("Set-Cookie", "sid=; Path=/; HttpOnly; SameSite=Strict; Max-Age=0");
  sendJsonOk();
}

inline void handleWifiScan() {
  if (!requireAuth()) return;
  int n = WiFi.scanNetworks(false, false);

  struct NetInfo { String ssid; int32_t rssi; bool open; };
  NetInfo nets[24];
  int count = 0;

  for (int i = 0; i < n && count < 24; i++) {
    String ss = WiFi.SSID(i);
    if (ss.length() == 0) continue;
    int32_t rssi = WiFi.RSSI(i);
    bool open = (WiFi.encryptionType(i) == WIFI_AUTH_OPEN);
    int dup = -1;
    for (int j = 0; j < count; j++) { if (nets[j].ssid == ss) { dup = j; break; } }
    if (dup >= 0) { if (rssi > nets[dup].rssi) nets[dup].rssi = rssi; }
    else { nets[count++] = { ss, rssi, open }; }
  }
  WiFi.scanDelete();

  std::sort(nets, nets + count, [](const NetInfo &a, const NetInfo &b) { return a.rssi > b.rssi; });

  addSecurityHeaders();
  String out = "{\"ok\":true,\"networks\":[";
  for (int i = 0; i < count; i++) {
    if (i > 0) out += ",";
    out += "{\"ssid\":\""; appendJsonEscaped(out, nets[i].ssid.c_str());
    out += "\",\"rssi\":" + String(nets[i].rssi) + ",\"open\":" + String(nets[i].open ? "true" : "false") + "}";
  }
  out += "]}";
  gWebServer.send(200, "application/json", out);
}

inline void handleSetupWifi() {
  if (!requireAuth(true)) return;
  String ssid = gWebServer.arg("ssid");
  String pass = gWebServer.arg("pass");
  bool useStatic = (gWebServer.arg("useStatic") == "1");
  String ipS = gWebServer.arg("ip");
  String gwS = gWebServer.arg("gw");
  String snS = gWebServer.arg("sn");

  ssid.trim();
  if (ssid.length() == 0 || ssid.length() > 32) { sendJsonErr(400, "SSID invalido"); return; }

  WiFi.mode(WIFI_AP_STA);
  WiFi.setSleep(false);
  WiFi.disconnect(false);
  delay(100);

  if (useStatic) {
    IPAddress sip, sgw, ssn, dns1(1, 1, 1, 1);
    if (!sip.fromString(ipS) || !sgw.fromString(gwS) || !ssn.fromString(snS)) {
      sendJsonErr(400, "IP Estatico, Gateway ou Mascara invalidos");
      return;
    }
    WiFi.config(sip, sgw, ssn, dns1);
  } else {
    WiFi.config(INADDR_NONE, INADDR_NONE, INADDR_NONE);
  }

  WiFi.setHostname(gConfig.hostname);
  WiFi.begin(ssid.c_str(), pass.c_str());

  uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - start) < 14000UL) {
    delay(150);
    yield();
  }

  if (WiFi.status() != WL_CONNECTED) {
    WiFi.disconnect(false);
    sendJsonErr(200, "Nao foi possivel conectar ao Wi-Fi. Verifique a senha e se a rede e 2.4 GHz.");
    return;
  }

  safeStrCopy(gConfig.wifiSsid, ssid.c_str(), sizeof(gConfig.wifiSsid));
  safeStrCopy(gConfig.wifiPass, pass.c_str(), sizeof(gConfig.wifiPass));
  gConfig.useStaticIp = useStatic;
  if (useStatic) {
    safeStrCopy(gConfig.staticIp, ipS.c_str(), sizeof(gConfig.staticIp));
    safeStrCopy(gConfig.gateway, gwS.c_str(), sizeof(gConfig.gateway));
    safeStrCopy(gConfig.subnet, snS.c_str(), sizeof(gConfig.subnet));
  }
  gConfig.wifiConfigured = true;
  if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar configuracao"); return; }

  String ipStr = WiFi.localIP().toString();
  String extra = "\"ip\":\"" + ipStr + "\",\"hostname\":\"";
  appendJsonEscaped(extra, gConfig.hostname);
  extra += "\"";
  sendJsonOk(extra);
}

inline void handleSetupFinish() {
  if (!requireAuth(true)) return;
  gPendingFinishSetup = true;
  gPendingFinishMs = millis() + 1200UL;
  sendJsonOk();
}

// ============================================================================
// Dashboard, Protection & Clients
// ============================================================================
inline void handleDashboard() {
  if (!requireAuth()) return;
  gStats.rotateHourlyIfNeeded();
  addSecurityHeaders();

  String out;
  out.reserve(4300);
  out = "{";
  out += "\"ip\":\"" + WiFi.localIP().toString() + "\",";
#if CONFIG_LWIP_IPV6
  String globalDnsV6 = WiFi.globalIPv6().toString();
  if (globalDnsV6 == "::") globalDnsV6 = "";
  out += "\"ipv6\":\"" + globalDnsV6 + "\",";
#else
  out += "\"ipv6\":\"\",";
#endif
  out += "\"gateway\":\"" + WiFi.gatewayIP().toString() + "\",";
  out += "\"hostname\":\""; appendJsonEscaped(out, gConfig.hostname); out += "\",";
  out += "\"ssid\":\""; appendJsonEscaped(out, gConfig.wifiSsid); out += "\",";
  out += "\"rssi\":" + String(WiFi.RSSI()) + ",";
  out += "\"dohUrl1\":\""; appendJsonEscaped(out, gConfig.dohUrl1); out += "\",";
  out += "\"upstreamMode\":" + String(gConfig.upstreamMode) + ",";
  out += "\"retentionDays\":" + String(gConfig.retentionDays) + ",";
  out += "\"dohServed\":" + String(gDnsServer.dohQueriesServed) + ",";
  out += "\"youtubeRestrict\":" + String(gConfig.youtubeRestrictMode) + ",";
  out += "\"safeSearch\":" + String(gConfig.safeSearchEnabled ? "true" : "false") + ",";
  out += "\"bedtimeActive\":" + String(gHashEngine.isBedtimeNow() ? "true" : "false") + ",";

  bool protActive = gDnsServer.isProtectionActiveNow();
  uint32_t pauseRem = gDnsServer.getPauseRemainingSec();
  const char *pmode = "on";
  if (!gConfig.protectionEnabled) pmode = "off";
  else if (pauseRem > 300) pmode = "pause30";
  else if (pauseRem > 0) pmode = "pause5";

  out += "\"protectionActive\":" + String(protActive ? "true" : "false") + ",";
  out += "\"protectionMode\":\"" + String(pmode) + "\",";
  out += "\"pauseRemainingSec\":" + String(pauseRem) + ",";

  out += "\"totalQueries\":" + String(gStats.data.totalQueries) + ",";
  out += "\"blockedQueries\":" + String(gStats.data.blockedQueries) + ",";
  out += "\"blockedPct\":" + String(gStats.getBlockedPercent(), 2) + ",";
  out += "\"avgLatencyMs\":" + String(gStats.getAvgLatencyMs(), 2) + ",";
  out += "\"cacheHitPct\":" + String(gStats.getCacheHitPercent(), 2) + ",";
  out += "\"latencyPaths\":{";
  const char *latencyPathNames[DNS_LATENCY_PATH_COUNT] = { "filter", "cache", "doh", "udp" };
  for (uint8_t i = 0; i < DNS_LATENCY_PATH_COUNT; i++) {
    if (i > 0) out += ",";
    const DnsLatencyMetric &metric = gDnsServer.latencyByPath[i];
    out += "\""; out += latencyPathNames[i]; out += "\":{";
    out += "\"count\":" + String(metric.count) + ",";
    out += "\"avgMs\":" + String(metric.averageMs(), 1) + "}";
  }
  out += "},";
  out += "\"dohProviders\":{";
  for (uint8_t i = 0; i < 2; i++) {
    if (i) out += ",";
    const DohProviderMetric &m = gDnsServer.dohProviderMetrics[i];
    uint8_t recentAttempts = 0, recentFailures = 0;
    gDnsServer.getRecentDohDiagnosticCounts(i, recentAttempts, recentFailures);
    out += i == 0 ? "\"primary\":{" : "\"backup\":{";
    out += "\"attempts\":" + String(m.attempts) + ",\"successes\":" + String(m.successes) + ",\"failures\":" + String(m.failures) + ",\"recentAttempts\":" + String(recentAttempts) + ",\"recentFailures\":" + String(recentFailures) + ",\"avgMs\":" + String(m.averageMs(), 1) + ",\"lastError\":" + String(m.lastErrorCode) + "}";
  }
  out += "},\"dohUdpFallbacks\":" + String(gDnsServer.dohUdpFallbacks) + ",";

  out += "\"totalHashes\":" + String(gHashEngine.totalHashes) + ",";
  out += "\"estRawBytes\":" + String(gHashEngine.estRawBytes) + ",";
  out += "\"syncRunning\":" + String(gHashEngine.sync.running ? "true" : "false") + ",";

  out += "\"uptimeSec\":" + String(millis() / 1000UL) + ",";
  out += "\"chipModel\":\""; appendJsonEscaped(out, ESP.getChipModel()); out += "\",";
  out += "\"freeHeap\":" + String(ESP.getFreeHeap()) + ",";
  out += "\"totalHeap\":" + String(ESP.getHeapSize()) + ",";
  out += "\"fsUsed\":" + String(LittleFS.usedBytes()) + ",";
  out += "\"fsTotal\":" + String(LittleFS.totalBytes()) + ",";
  out += "\"freePsram\":" + String(ESP.getFreePsram()) + ",";
  out += "\"totalPsram\":" + String(ESP.getPsramSize()) + ",";
  out += "\"cacheUsed\":" + String(gDnsServer.getCacheUsedCount()) + ",";
  out += "\"cacheMax\":" + String(DNS_CACHE_SLOTS) + ",";

  out += "\"hourlyAllowed\":[";
  for (int i = 0; i < 24; i++) { if (i > 0) out += ","; out += String(gStats.data.hourlyAllowed[i]); }
  out += "],\"hourlyBlocked\":[";
  for (int i = 0; i < 24; i++) { if (i > 0) out += ","; out += String(gStats.data.hourlyBlocked[i]); }
  out += "],";

  DailyStatEntry sortedD[MAX_HISTORY_DAYS];
  int dCount = 0;
  for (int i = 0; i < MAX_HISTORY_DAYS; i++) {
    if (gStats.data.dailyHistory[i].dayIndex > 0) sortedD[dCount++] = gStats.data.dailyHistory[i];
  }
  std::sort(sortedD, sortedD + dCount, [](const DailyStatEntry &a, const DailyStatEntry &b) { return a.dayIndex < b.dayIndex; });
  int startD = (dCount > 30) ? (dCount - 30) : 0;
  out += "\"dailyHistory\":[";
  for (int i = startD; i < dCount; i++) {
    if (i > startD) out += ",";
    out += "{\"d\":" + String(sortedD[i].dayIndex) + ",\"a\":" + String(sortedD[i].allowed) + ",\"b\":" + String(sortedD[i].blocked) + "}";
  }
  out += "],";

  TopDomainEntry sortedB[TOP_TABLE_SIZE];
  memcpy(sortedB, gStats.topBlocked, sizeof(sortedB));
  std::sort(sortedB, sortedB + TOP_TABLE_SIZE, [](const TopDomainEntry &a, const TopDomainEntry &b) { return a.count > b.count; });
  out += "\"topBlocked\":[";
  bool first = true;
  for (int i = 0; i < TOP_REPORT_COUNT && sortedB[i].count > 0; i++) {
    if (!first) out += ",";
    out += "{\"name\":\""; appendJsonEscaped(out, sortedB[i].domain);
    out += "\",\"count\":" + String(sortedB[i].count) + "}";
    first = false;
  }
  out += "],";

  TopDomainEntry sortedQ[TOP_TABLE_SIZE];
  memcpy(sortedQ, gStats.topQueried, sizeof(sortedQ));
  std::sort(sortedQ, sortedQ + TOP_TABLE_SIZE, [](const TopDomainEntry &a, const TopDomainEntry &b) { return a.count > b.count; });
  out += "\"topQueried\":[";
  first = true;
  for (int i = 0; i < TOP_REPORT_COUNT && sortedQ[i].count > 0; i++) {
    if (!first) out += ",";
    out += "{\"name\":\""; appendJsonEscaped(out, sortedQ[i].domain);
    out += "\",\"count\":" + String(sortedQ[i].count) + "}";
    first = false;
  }
  out += "],";

  TopClientEntry sortedC[TOP_TABLE_SIZE];
  memcpy(sortedC, gStats.topClients, sizeof(sortedC));
  std::sort(sortedC, sortedC + TOP_TABLE_SIZE, [](const TopClientEntry &a, const TopClientEntry &b) { return a.count > b.count; });
  out += "\"topClients\":[";
  first = true;
  for (int i = 0; i < TOP_REPORT_COUNT && sortedC[i].count > 0; i++) {
    if (!first) out += ",";
    const char *cname = gStats.getClientName(sortedC[i].ip);
    uint8_t cicon = gStats.getClientIcon(sortedC[i].ip);
    out += "{\"ip\":\"" + ipToStr(sortedC[i].ip) + "\",\"name\":\"";
    appendJsonEscaped(out, cname);
    out += "\",\"icon\":" + String(cicon) + ",\"count\":" + String(sortedC[i].count) + ",\"blocked\":" + String(sortedC[i].blocked) + "}";
    first = false;
  }
  out += "]}";

  gWebServer.send(200, "application/json", out);
}

inline void handleDohDiagnosticsExport() {
  // GET is read-only and authenticated by the session cookie; CSRF headers are POST-only.
  if (!requireAuth()) return;
  addSecurityHeaders();
  gWebServer.sendHeader("Content-Disposition", "attachment; filename=adblock-doh-diagnostics.csv");
  gWebServer.send(200, "text/csv; charset=utf-8", gDnsServer.dohDiagnosticsCsv());
}

inline void handleIpv6Diagnostics() {
  if (!requireAuth()) return;
  addSecurityHeaders();
  gWebServer.sendHeader("Cache-Control", "no-store");
  String out;
  out.reserve(6000);
  out = "{";
  gIPv6Diagnostics.appendJson(out, WiFi.status() == WL_CONNECTED,
                              gDnsServer.running, gDnsServer.clientSocketBindOk);
  out += "}";
  gWebServer.send(200, "application/json", out);
}

inline void handleRenameClient() {
  if (!requireAuth(true)) return;
  String ipS = gWebServer.arg("ip");
  String nm  = gWebServer.arg("name");
  int icon   = gWebServer.hasArg("icon") ? gWebServer.arg("icon").toInt() : 255;
  IPAddress ip;
  if (!ip.fromString(ipS)) { sendJsonErr(400, "IP invalido"); return; }
  nm.trim();
  if (nm.length() > 31 || nm.indexOf('|') >= 0 || nm.indexOf('\r') >= 0 || nm.indexOf('\n') >= 0) {
    sendJsonErr(400, "Nome invalido (maximo 31 caracteres)"); return;
  }
  if (!gStats.setCustomClientName((uint32_t)ip, nm.c_str(), (uint8_t)icon)) {
    sendJsonErr(500, "Falha ao gravar nome do dispositivo"); return;
  }
  sendJsonOk();
}

inline void handleProtection() {
  if (!requireAuth(true)) return;
  String m = gWebServer.arg("mode");
  if (m == "on") {
    gConfig.protectionEnabled = true;
    gDnsServer.setPauseSeconds(0);
    if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar configuracao"); return; }
  } else if (m == "pause5") {
    gConfig.protectionEnabled = true;
    gDnsServer.setPauseSeconds(300); // Monotonic 5 min pause — DNS keeps resolving!
  } else if (m == "pause30") {
    gConfig.protectionEnabled = true;
    gDnsServer.setPauseSeconds(1800); // Monotonic 30 min pause — DNS keeps resolving!
  } else if (m == "off") {
    gConfig.protectionEnabled = false;
    gDnsServer.setPauseSeconds(0);
    if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar configuracao"); return; }
  }
  sendJsonOk();
}

// ============================================================================
// Query Log, Lists, Rules, Parental & Settings
// ============================================================================
inline void appendLogRingJson(String &out, const QueryLogEntry *ring, int ringSize, int head) {
  out += "[";
  bool first = true;
  for (int i = 0; i < ringSize; i++) {
    int idx = (head - 1 - i + ringSize) % ringSize;
    const QueryLogEntry &e = ring[idx];
    if (!e.valid) continue;
    if (!first) out += ",";
    const char *cname = gStats.getClientName(e.clientIp);
    out += "{\"ts\":" + String(e.timestamp) + ",\"domain\":\"";
    appendJsonEscaped(out, e.domain);
    out += "\",\"client\":\"";
    IPAddress parsedClientAddress;
    if (e.clientAddress[0] && parsedClientAddress.fromString(e.clientAddress) &&
        parsedClientAddress.type() == IPv6) {
      char maskedClientAddress[40];
      snprintf(maskedClientAddress, sizeof(maskedClientAddress),
               "%02x%02x:%02x%02x:%02x%02x:%02x%02x:****:****:****:****",
               (unsigned)parsedClientAddress[0], (unsigned)parsedClientAddress[1],
               (unsigned)parsedClientAddress[2], (unsigned)parsedClientAddress[3],
               (unsigned)parsedClientAddress[4], (unsigned)parsedClientAddress[5],
               (unsigned)parsedClientAddress[6], (unsigned)parsedClientAddress[7]);
      appendJsonEscaped(out, maskedClientAddress);
    } else {
      appendJsonEscaped(out, e.clientAddress[0] ? e.clientAddress : ipToStr(e.clientIp).c_str());
    }
    out += "\",\"clientName\":\"";
    appendJsonEscaped(out, cname);
        out += "\",\"qtype\":" + String(e.qtype) +
          ",\"status\":" + String(e.status) + ",\"lat\":" + String(e.latencyMs) + "}";
    first = false;
  }
  out += "]";
}

inline void handleQueryLog() {
  if (!requireAuth()) return;
  addSecurityHeaders();
  String view = gWebServer.arg("view");
  uint16_t blkCnt = 0;
  for (int i = 0; i < BLOCKED_LOG_SIZE; i++) {
    if (gStats.blockedRing[i].valid) blkCnt++;
  }

  String out;
  if (view == "blocked") {
    out.reserve(4608);
    out = "{\"blockedCount\":" + String(blkCnt) + ",\"blockedEntries\":";
    appendLogRingJson(out, gStats.blockedRing, BLOCKED_LOG_SIZE, gStats.blockedHead);
    out += "}";
  } else if (view == "all") {
    out.reserve(4608);
    out = "{\"blockedCount\":" + String(blkCnt) + ",\"entries\":";
    appendLogRingJson(out, gStats.logRing, QUERY_LOG_SIZE, gStats.logHead);
    out += "}";
  } else {
    out.reserve(8192);
    out = "{\"blockedCount\":" + String(blkCnt) + ",\"entries\":";
    appendLogRingJson(out, gStats.logRing, QUERY_LOG_SIZE, gStats.logHead);
    out += ",\"blockedEntries\":";
    appendLogRingJson(out, gStats.blockedRing, BLOCKED_LOG_SIZE, gStats.blockedHead);
    out += "}";
  }
  gWebServer.send(200, "application/json", out);
}

inline void handleGetLists() {
  if (!requireAuth()) return;
  addSecurityHeaders();
  size_t total = LittleFS.totalBytes();
  size_t used  = LittleFS.usedBytes();
  size_t freeB = (total > used) ? (total - used) : 0;

  String out;
  out.reserve(3200);
  out = "{\"totalHashes\":" + String(gHashEngine.totalHashes) +
        ",\"estRawBytes\":" + String(gHashEngine.estRawBytes) +
        ",\"fsTotal\":" + String(total) +
        ",\"fsFree\":" + String(freeB) +
        ",\"autoUpdateMode\":" + String(gConfig.autoUpdateMode) +
        ",\"lists\":[";
  for (uint8_t i = 0; i < gConfig.listCount; i++) {
    if (i > 0) out += ",";
    out += "{\"name\":\""; appendJsonEscaped(out, gConfig.lists[i].name);
    out += "\",\"url\":\""; appendJsonEscaped(out, gConfig.lists[i].url);
    out += "\",\"enabled\":" + String(gConfig.lists[i].enabled ? "true" : "false") +
           ",\"count\":" + String(gConfig.lists[i].domainCount) +
           ",\"httpCode\":" + String(gListLastStatus[i]) + "}";
  }
  out += "]}";
  gWebServer.send(200, "application/json", out);
}

inline void handleListToggle() {
  if (!requireAuth(true)) return;
  int idx = gWebServer.arg("idx").toInt();
  bool en = (gWebServer.arg("enabled") == "1");
  if (idx < 0 || idx >= gConfig.listCount) { sendJsonErr(400, "Indice invalido"); return; }
  gConfig.lists[idx].enabled = en;
  if (!en) {
    gConfig.lists[idx].domainCount = 0;
    gConfig.lists[idx].lastUpdated = 0;
    gListLastStatus[idx] = 0;
  }
  if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar configuracao"); return; }
  gHashEngine.requestBackgroundSync(!en); // Incremental when enabling, full rebuild when disabling
  sendJsonOk();
}

inline void handleListAdd() {
  if (!requireAuth(true)) return;
  if (gConfig.listCount >= MAX_BLOCKLISTS) { sendJsonErr(400, "Limite maximo de 16 listas atingido"); return; }
  String name = gWebServer.arg("name");
  String url  = gWebServer.arg("url");
  name.trim(); url.trim();
  if (name.length() == 0 || !isSafePublicUrl(url.c_str(), false)) {
    sendJsonErr(400, "URL invalida ou bloqueada por seguranca (use URL publica https://)");
    return;
  }
  // Prevent duplicates
  for (uint8_t i = 0; i < gConfig.listCount; i++) {
    if (url.equalsIgnoreCase(gConfig.lists[i].url)) {
      gConfig.lists[i].enabled = true;
      if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar lista"); return; }
      gHashEngine.requestBackgroundSync(false); // Incremental only
      sendJsonOk();
      return;
    }
  }
  BlocklistSource &dst = gConfig.lists[gConfig.listCount++];
  safeStrCopy(dst.name, name.c_str(), sizeof(dst.name));
  safeStrCopy(dst.url, url.c_str(), sizeof(dst.url));
  dst.enabled = true;
  dst.domainCount = 0;
  dst.lastUpdated = 0;
  gListLastStatus[gConfig.listCount - 1] = 0;
  if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar lista"); return; }
  gHashEngine.requestBackgroundSync(false); // Incremental: downloads ONLY this new list!
  sendJsonOk();
}

inline void handleListDelete() {
  if (!requireAuth(true)) return;
  int idx = gWebServer.arg("idx").toInt();
  if (idx < 0 || idx >= gConfig.listCount) { sendJsonErr(400, "Indice invalido"); return; }
  for (int i = idx; i < gConfig.listCount - 1; i++) {
    gConfig.lists[i] = gConfig.lists[i + 1];
    gListLastStatus[i] = gListLastStatus[i + 1];
  }
  gConfig.listCount--;
  if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar lista"); return; }
  gHashEngine.requestBackgroundSync(true); // Full rebuild to remove deleted list hashes
  sendJsonOk();
}

inline void handleListSchedule() {
  if (!requireAuth(true)) return;
  int m = gWebServer.arg("mode").toInt();
  if (m < 0 || m > 2) m = 0;
  gConfig.autoUpdateMode = (uint8_t)m;
  if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar agendamento"); return; }
  sendJsonOk();
}

inline void handleSyncStart() {
  if (!requireAuth(true)) return;
  if (gHashEngine.startSyncAsync()) {
    gDnsServer.clearCache();
    sendJsonOk();
  } else {
    sendJsonErr(200, gHashEngine.sync.message);
  }
}

inline void handleSyncStatus() {
  if (!requireAuth()) return;
  addSecurityHeaders();
  const SyncProgress &s = gHashEngine.sync;
  String out = "{";
  out += "\"running\":" + String(s.running ? "true" : "false") + ",";
  out += "\"done\":" + String(s.done ? "true" : "false") + ",";
  out += "\"hadError\":" + String(s.hadError ? "true" : "false") + ",";
  out += "\"flashLimit\":" + String(s.flashLimitReached ? "true" : "false") + ",";
  out += "\"usedPsram\":" + String(s.usedPsram ? "true" : "false") + ",";
  out += "\"phase\":" + String(s.phase) + ",";
  out += "\"currentListIdx\":" + String(s.currentListIdx) + ",";
  out += "\"currentListName\":\""; appendJsonEscaped(out, s.currentListName); out += "\",";
  out += "\"totalEnabledLists\":" + String(s.totalEnabledLists) + ",";
  out += "\"linesParsed\":" + String(s.linesParsed) + ",";
  out += "\"hashesCollected\":" + String(s.hashesCollected) + ",";
  out += "\"uniqueHashes\":" + String(s.uniqueHashes) + ",";
  out += "\"compactBucket\":" + String(s.compactBucket) + ",";
  out += "\"message\":\""; appendJsonEscaped(out, s.message); out += "\"}";
  gWebServer.send(200, "application/json", out);
}

inline void handleFilterCheck() {
  if (!requireAuth()) return;
  String domain = gWebServer.arg("domain");
  char normalized[128];
  if (!normalizeDomain(domain.c_str(), normalized, sizeof(normalized))) {
    sendJsonErr(400, "Dominio invalido");
    return;
  }

  uint8_t result = gHashEngine.checkDomain(normalized);
  const char *reason = "permitido";
  bool blocked = false;
  if (result == QS_BLOCKED_LIST || result == QS_BLOCKED_CUSTOM || result == QS_BLOCKED_CATEGORY || result == QS_BLOCKED_APP ||
      result == QS_BLOCKED_BEDTIME || result == QS_BLOCKED_NATIVE) {
    blocked = true;
  }
  if (result == QS_WHITELISTED) reason = "permitido pela lista de excecoes";
  else if (result == QS_BLOCKED_LIST) reason = "lista de bloqueio sincronizada";
  else if (result == QS_BLOCKED_CUSTOM) reason = "bloqueio manual";
  else if (result == QS_BLOCKED_CATEGORY) reason = "categoria bloqueada";
  else if (result == QS_BLOCKED_APP) reason = "site ou aplicativo bloqueado";
  else if (result == QS_BLOCKED_BEDTIME) reason = "pausa de horario";
  else if (result == QS_BLOCKED_NATIVE) reason = "rastreador nativo";

  String out = "{\"domain\":\""; appendJsonEscaped(out, normalized);
  out += "\",\"blocked\":" + String(blocked ? "true" : "false");
  out += ",\"reason\":\""; appendJsonEscaped(out, reason);
  out += "\",\"protectionActive\":" + String(gDnsServer.isProtectionActiveNow() ? "true" : "false") + "}";
  addSecurityHeaders();
  gWebServer.send(200, "application/json", out);
}

inline void handleGetRules() {
  if (!requireAuth()) return;
  addSecurityHeaders();
  String out = "{\"nativeMask\":" + String(gConfig.nativeTrackersMask) +
               ",\"categoriesMask\":" + String(gConfig.categoriesMask) +
               ",\"appsMask\":" + String(gConfig.blockedAppsMask) +
               ",\"youtubeRestrict\":" + String(gConfig.youtubeRestrictMode) +
               ",\"safeSearch\":" + String(gConfig.safeSearchEnabled ? "true" : "false") +
               ",\"bedtimeEnabled\":" + String(gConfig.bedtimeEnabled ? "true" : "false") +
               ",\"bedtimeStart\":" + String(gConfig.bedtimeStartHour) +
               ",\"bedtimeEnd\":" + String(gConfig.bedtimeEndHour) +
               ",\"tzOffsetHours\":" + String(gConfig.tzOffsetHours) +
               ",\"ntpSynced\":" + String(time(nullptr) >= 1700000000 ? "true" : "false") +
               ",\"bedtimeActive\":" + String(gHashEngine.isBedtimeNow() ? "true" : "false") +
               ",\"deny\":" + gHashEngine.readCustomDomainListJson(false) +
               ",\"allow\":" + gHashEngine.readCustomDomainListJson(true) + "}";
  gWebServer.send(200, "application/json", out);
}

inline void handleSaveParental() {
  if (!requireAuth(true)) return;
  if (gWebServer.hasArg("ytMode")) {
    int m = gWebServer.arg("ytMode").toInt();
    if (m < 0 || m > 2) m = 0;
    gConfig.youtubeRestrictMode = (uint8_t)m;
  }
  if (gWebServer.hasArg("safeSearch")) gConfig.safeSearchEnabled = (gWebServer.arg("safeSearch") == "1");
  if (gWebServer.hasArg("bedEnabled")) gConfig.bedtimeEnabled = (gWebServer.arg("bedEnabled") == "1");
  if (gWebServer.hasArg("bedStart")) { int h = gWebServer.arg("bedStart").toInt(); if (h >= 0 && h <= 23) gConfig.bedtimeStartHour = (uint8_t)h; }
  if (gWebServer.hasArg("bedEnd"))   { int h = gWebServer.arg("bedEnd").toInt();   if (h >= 0 && h <= 23) gConfig.bedtimeEndHour = (uint8_t)h; }
  if (gWebServer.hasArg("tzOffset")) {
    int tz = gWebServer.arg("tzOffset").toInt();
    if (tz < -12 || tz > 14) { sendJsonErr(400, "Fuso horario invalido"); return; }
    gConfig.tzOffsetHours = (int8_t)tz;
    configureNtpTimezone();
  }
  gDnsServer.clearCache();
  if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar configuracao"); return; }
  sendJsonOk();
}

inline void handleFilterToggle() {
  if (!requireAuth(true)) return;
  String grp = gWebServer.arg("group");
  int bit = gWebServer.arg("bit").toInt();
  bool en = (gWebServer.arg("enabled") == "1");

  if (grp == "native" && bit >= 0 && bit < MAX_NATIVE_TRACKERS) {
    if (en) gConfig.nativeTrackersMask |= (uint16_t)(1U << bit);
    else    gConfig.nativeTrackersMask &= (uint16_t)~(1U << bit);
  } else if (grp == "category" && bit >= 0 && bit < MAX_CATEGORIES) {
    if (en) gConfig.categoriesMask |= (uint16_t)(1U << bit);
    else    gConfig.categoriesMask &= (uint16_t)~(1U << bit);
  } else if (grp == "app" && bit >= 0 && bit < MAX_APPS_GAMES && bit != 8 && bit != 17) {
    if (en) gConfig.blockedAppsMask |= (1UL << bit);
    else    gConfig.blockedAppsMask &= ~(1UL << bit);
  } else {
    sendJsonErr(400, "Filtro invalido");
    return;
  }

  gHashEngine.rebuildBuiltinHashes();
  gDnsServer.clearCache();
  if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar configuracao DNS"); return; }
  if (grp == "native" || (grp == "category" && bit < 3)) {
    gHashEngine.requestBackgroundSync(!en); // Incremental when enabling, full rebuild when disabling
  }
  sendJsonOk();
}

inline void handleRuleAdd() {
  if (!requireAuth(true)) return;
  String type = gWebServer.arg("type");
  String dom  = gWebServer.arg("domain");
  if (type != "allow" && type != "deny") { sendJsonErr(400, "Tipo de regra invalido"); return; }
  bool isAllow = (type == "allow");
  if (gHashEngine.addCustomDomain(isAllow, dom.c_str())) {
    gDnsServer.clearCache();
    sendJsonOk();
  } else {
    sendJsonErr(gLittleFsReady ? 400 : 503, "Regra invalida, limite atingido ou LittleFS indisponivel");
  }
}

inline void handleRuleRemove() {
  if (!requireAuth(true)) return;
  String type = gWebServer.arg("type");
  String dom  = gWebServer.arg("domain");
  if (type != "allow" && type != "deny") { sendJsonErr(400, "Tipo de regra invalido"); return; }
  bool isAllow = (type == "allow");
  if (!gHashEngine.removeCustomDomain(isAllow, dom.c_str())) {
    sendJsonErr(gLittleFsReady ? 400 : 503, "Regra ausente ou falha ao persistir remocao"); return;
  }
  gDnsServer.clearCache();
  sendJsonOk();
}

inline bool parseRewriteMatch(const String &value, bool &wildcard) {
  if (value == "exact") { wildcard = false; return true; }
  if (value == "wildcard") { wildcard = true; return true; }
  return false;
}

inline bool parseRewriteEnabled(const String &value, bool &enabled) {
  if (value == "1" || value == "true") { enabled = true; return true; }
  if (value == "0" || value == "false") { enabled = false; return true; }
  return false;
}

inline void handleGetRewrites() {
  if (!requireAuth()) return;
  addSecurityHeaders();
  gWebServer.sendHeader("Cache-Control", "no-store");
  String out;
  out.reserve(14000);
  gDnsRewrites.appendJson(out);
  gWebServer.send(200, "application/json", out);
}

inline void sendRewriteMutationResult(bool ok) {
  if (!ok) {
    bool available = gLittleFsReady && gDnsRewrites.state != DNS_REWRITE_INVALID && gDnsRewrites.state != DNS_REWRITE_UNAVAILABLE;
    int status = !available ? 503 : !gDnsRewrites.lastWriteOk ? 500 : 400;
    sendJsonErr(status, gDnsRewrites.lastError[0] ? gDnsRewrites.lastError : "Falha ao persistir DNS Rewrite");
    return;
  }
  sendJsonOk("\"used\":" + String(gDnsRewrites.size()) + ",\"capacity\":" + String(DNS_REWRITE_CAPACITY));
}

inline void handleRewriteAdd() {
  if (!requireAuth(true)) return;
  bool wildcard, enabled;
  if (!parseRewriteMatch(gWebServer.arg("match"), wildcard) ||
      !parseRewriteEnabled(gWebServer.arg("enabled"), enabled)) {
    sendJsonErr(400, "Correspondencia ou estado invalido"); return;
  }
  bool ok = gDnsRewrites.add(gWebServer.arg("domain").c_str(), gWebServer.arg("type").c_str(),
                             gWebServer.arg("target").c_str(), wildcard, enabled);
  if (ok) gDnsServer.clearCache();
  sendRewriteMutationResult(ok);
}

inline void handleRewriteEdit() {
  if (!requireAuth(true)) return;
  bool oldWildcard, wildcard, enabled;
  if (!parseRewriteMatch(gWebServer.arg("oldMatch"), oldWildcard) ||
      !parseRewriteMatch(gWebServer.arg("match"), wildcard) ||
      !parseRewriteEnabled(gWebServer.arg("enabled"), enabled)) {
    sendJsonErr(400, "Correspondencia ou estado invalido"); return;
  }
  bool ok = gDnsRewrites.edit(gWebServer.arg("oldDomain").c_str(), gWebServer.arg("oldType").c_str(), oldWildcard,
                              gWebServer.arg("domain").c_str(), gWebServer.arg("type").c_str(),
                              gWebServer.arg("target").c_str(), wildcard, enabled);
  if (ok) gDnsServer.clearCache();
  sendRewriteMutationResult(ok);
}

inline void handleRewriteToggle() {
  if (!requireAuth(true)) return;
  bool wildcard, enabled;
  if (!parseRewriteMatch(gWebServer.arg("match"), wildcard) ||
      !parseRewriteEnabled(gWebServer.arg("enabled"), enabled)) {
    sendJsonErr(400, "Correspondencia ou estado invalido"); return;
  }
  bool ok = gDnsRewrites.toggle(gWebServer.arg("domain").c_str(), gWebServer.arg("type").c_str(), wildcard, enabled);
  if (ok) gDnsServer.clearCache();
  sendRewriteMutationResult(ok);
}

inline void handleRewriteDelete() {
  if (!requireAuth(true)) return;
  bool wildcard;
  if (!parseRewriteMatch(gWebServer.arg("match"), wildcard)) { sendJsonErr(400, "Correspondencia invalida"); return; }
  bool ok = gDnsRewrites.remove(gWebServer.arg("domain").c_str(), gWebServer.arg("type").c_str(), wildcard);
  if (ok) gDnsServer.clearCache();
  sendRewriteMutationResult(ok);
}

inline void handleGetSettings() {
  if (!requireAuth()) return;
  addSecurityHeaders();
  String out = "{";
  out += "\"upstreamMode\":" + String(gConfig.upstreamMode) + ",";
  out += "\"dohUrl1\":\""; appendJsonEscaped(out, gConfig.dohUrl1); out += "\",";
  out += "\"dohUrl2\":\""; appendJsonEscaped(out, gConfig.dohUrl2); out += "\",";
  out += "\"upstream1\":\""; appendJsonEscaped(out, gConfig.upstream1); out += "\",";
  out += "\"upstream2\":\""; appendJsonEscaped(out, gConfig.upstream2); out += "\",";
  out += "\"blockMode\":" + String(gConfig.blockMode) + ",";
  out += "\"cacheEnabled\":" + String(gConfig.cacheEnabled ? "true" : "false") + ",";
  out += "\"blockIPv6Ads\":" + String(gConfig.blockIPv6Ads ? "true" : "false") + ",";
  out += "\"retentionDays\":" + String(gConfig.retentionDays) + ",";
  out += "\"apSsid\":\""; appendJsonEscaped(out, gConfig.apSsid); out += "\",";
  out += "\"apHidden\":" + String(gConfig.apHidden ? "true" : "false") + ",";
  out += "\"recoveryApEnabled\":" + String(gConfig.recoveryApEnabled ? "true" : "false") + ",";
  out += "\"wifiSsid\":\""; appendJsonEscaped(out, gConfig.wifiSsid); out += "\",";
  out += "\"hostname\":\""; appendJsonEscaped(out, gConfig.hostname); out += "\",";
  out += "\"useStaticIp\":" + String(gConfig.useStaticIp ? "true" : "false") + ",";
  out += "\"staticIp\":\""; appendJsonEscaped(out, gConfig.staticIp); out += "\",";
  out += "\"gateway\":\""; appendJsonEscaped(out, gConfig.gateway); out += "\",";
  out += "\"subnet\":\""; appendJsonEscaped(out, gConfig.subnet); out += "\",";
  out += "\"adminUser\":\""; appendJsonEscaped(out, gConfig.adminUser); out += "\"}";
  gWebServer.send(200, "application/json", out);
}

inline void handleSaveDnsSettings() {
  if (!requireAuth(true)) return;
  uint8_t mode = (uint8_t)(gWebServer.arg("upmode").toInt() == 1 ? 1 : 0);
  String doh1 = gWebServer.arg("doh1");
  String doh2 = gWebServer.arg("doh2");
  String up1  = gWebServer.arg("up1");
  String up2  = gWebServer.arg("up2");
  doh1.trim(); doh2.trim();

  if (mode == 0) {
    ParsedDohUrl check;
    if (!parseDohUrl(doh1.c_str(), check)) {
      sendJsonErr(400, "URL DoH Primaria invalida (use URL publica https://.../dns-query)");
      return;
    }
    if (doh2.length() > 0 && !parseDohUrl(doh2.c_str(), check)) {
      sendJsonErr(400, "URL DoH Secundaria invalida (use URL publica https://...)");
      return;
    }
  }

  gConfig.upstreamMode = mode;
  safeStrCopy(gConfig.dohUrl1, doh1.c_str(), sizeof(gConfig.dohUrl1));
  safeStrCopy(gConfig.dohUrl2, doh2.c_str(), sizeof(gConfig.dohUrl2));

  IPAddress testIp;
  if (testIp.fromString(up1)) safeStrCopy(gConfig.upstream1, up1.c_str(), sizeof(gConfig.upstream1));
  if (testIp.fromString(up2)) safeStrCopy(gConfig.upstream2, up2.c_str(), sizeof(gConfig.upstream2));
  gConfig.blockMode = (uint8_t)(gWebServer.arg("bmode").toInt() == 1 ? 1 : 0);
  gConfig.cacheEnabled = (gWebServer.arg("cache") == "1");
  gConfig.blockIPv6Ads = (gWebServer.arg("ipv6") == "1");

  if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar configuracao DNS"); return; }
  gDnsServer.notifyUpstreamConfigChanged();
  enforceSafeOutboundDns();
  sendJsonOk();
}

inline void handleSaveRetention() {
  if (!requireAuth(true)) return;
  int d = gWebServer.arg("days").toInt();
  if (d < 1) d = 1;
  if (d > MAX_HISTORY_DAYS) d = MAX_HISTORY_DAYS;
  uint16_t previousRetention = gConfig.retentionDays;
  PersistentStats previousStats = gStats.data;
  gConfig.retentionDays = (uint16_t)d;
  if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar retencao"); return; }
  gStats.applyRetentionPruning();
  if (!gStats.saveToFlash()) {
    gStats.data = previousStats;
    gConfig.retentionDays = previousRetention;
    saveConfig();
    sendJsonErr(500, "Falha ao gravar estatisticas"); return;
  }
  sendJsonOk();
}

inline void handleSaveApSecurity() {
  if (!requireAuth(true)) return;
  String ssid = gWebServer.arg("apSsid");
  String pass = gWebServer.arg("apPass");
  bool hidden = (gWebServer.arg("apHidden") == "1");
  bool recAp  = (gWebServer.arg("recAp") == "1");

  ssid.trim();
  if (ssid.length() < 1 || ssid.length() > 32) { sendJsonErr(400, "Nome do AP deve ter entre 1 e 32 caracteres"); return; }
  if (pass.length() > 0 && (pass.length() < 8 || pass.length() > 63)) { sendJsonErr(400, "Senha WPA2 deve ter entre 8 e 63 caracteres"); return; }

  safeStrCopy(gConfig.apSsid, ssid.c_str(), sizeof(gConfig.apSsid));
  if (pass.length() >= 8) safeStrCopy(gConfig.apPass, pass.c_str(), sizeof(gConfig.apPass));
  gConfig.apHidden = hidden;
  gConfig.recoveryApEnabled = recAp;
  if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar seguranca do AP"); return; }
  sendJsonOk();
}

inline void handleClearCache() {
  if (!requireAuth(true)) return;
  gDnsServer.clearCache();
  sendJsonOk();
}

inline void handleSaveNetworkSettings() {
  if (!requireAuth(true)) return;
  String ssid = gWebServer.arg("ssid");
  String pass = gWebServer.arg("pass");
  String host = gWebServer.arg("host");
  bool useStatic = (gWebServer.arg("useStatic") == "1");
  String ipS = gWebServer.arg("ip");
  String gwS = gWebServer.arg("gw");
  String snS = gWebServer.arg("sn");

  ssid.trim(); host.trim(); ipS.trim(); gwS.trim(); snS.trim();

  if (host.length() > 0) {
    if (host.length() > 30) {
      sendJsonErr(400, "Hostname invalido (maximo 30 caracteres)");
      return;
    }
    for (size_t i = 0; i < host.length(); i++) {
      char c = host[i];
      if (!isalnum((unsigned char)c) && c != '-') {
        sendJsonErr(400, "Hostname invalido (use apenas letras, numeros e hifen)");
        return;
      }
    }
  }

  if (useStatic) {
    IPAddress tmpIp, tmpGw, tmpSn;
    if (!tmpIp.fromString(ipS) || !tmpGw.fromString(gwS) || !tmpSn.fromString(snS)) {
      sendJsonErr(400, "IP estatico, Gateway ou Mascara invalidos");
      return;
    }
    safeStrCopy(gConfig.staticIp, ipS.c_str(), sizeof(gConfig.staticIp));
    safeStrCopy(gConfig.gateway, gwS.c_str(), sizeof(gConfig.gateway));
    safeStrCopy(gConfig.subnet, snS.c_str(), sizeof(gConfig.subnet));
  }

  if (ssid.length() > 0) safeStrCopy(gConfig.wifiSsid, ssid.c_str(), sizeof(gConfig.wifiSsid));
  if (pass.length() > 0) safeStrCopy(gConfig.wifiPass, pass.c_str(), sizeof(gConfig.wifiPass));
  if (host.length() > 0) safeStrCopy(gConfig.hostname, host.c_str(), sizeof(gConfig.hostname));
  gConfig.useStaticIp = useStatic;
  gConfig.wifiConfigured = true;
  if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar rede"); return; }
  if (!gStats.saveToFlash()) { sendJsonErr(500, "Falha ao gravar estatisticas"); return; }
  gPendingReboot = true;
  gPendingRebootMs = millis() + 1200UL;
  sendJsonOk();
}

inline void handleSaveAccountSettings() {
  if (!requireAuth(true)) return;
  String u = gWebServer.arg("user");
  String p = gWebServer.arg("pass");
  u.trim();
  if (u.length() < 3 || p.length() < 4) { sendJsonErr(400, "Usuario >= 3 e senha >= 4 caracteres"); return; }
  setAdminCredentials(u.c_str(), p.c_str());
  if (!saveConfig()) { sendJsonErr(500, "Falha ao gravar credenciais"); return; }
  invalidateAllSessions();
  String tok = createSessionToken();
  gWebServer.sendHeader("Set-Cookie", "sid=" + tok + "; Path=/; HttpOnly; SameSite=Strict; Max-Age=86400");
  sendJsonOk();
}

inline void handleResetStats() {
  if (!requireAuth(true)) return;
  if (!gStats.resetAll()) { sendJsonErr(500, "Falha ao redefinir estatisticas"); return; }
  sendJsonOk();
}

inline void handleReboot() {
  if (!requireAuth(true)) return;
  if (!gStats.saveToFlash()) { sendJsonErr(500, "Falha ao gravar estatisticas antes da reinicializacao"); return; }
  gPendingReboot = true;
  gPendingRebootMs = millis() + 1000UL;
  sendJsonOk();
}

inline void handleFactoryReset() {
  if (!requireAuth(true)) return;
  if (!factoryResetSystem()) { sendJsonErr(500, "Falha durante restauracao de fabrica"); return; }
  gPendingReboot = true;
  gPendingRebootMs = millis() + 1200UL;
  sendJsonOk();
}

#if defined(ADBLOCK_ESP32_ENABLE_OTA)
inline void handleFirmwareUploadChunk() {
  HTTPUpload &upload = gWebServer.upload();
  if (upload.status == UPLOAD_FILE_START) {
    gOtaUploadAuthorized = false;
    gOtaUploadStarted = false;
    gOtaUploadSucceeded = false;
    gOtaUploadBytes = 0;
    gOtaUploadExpected = 0;
    gOtaUploadError[0] = '\0';

    if (!gWebServer.hasHeader("X-Requested-With") ||
        gWebServer.header("X-Requested-With") != "AdBlock-ESP32") {
      safeStrCopy(gOtaUploadError, "Requisição bloqueada pela proteção CSRF", sizeof(gOtaUploadError));
      return;
    }
    if (!isAuthenticatedRequest()) {
      safeStrCopy(gOtaUploadError, "Sessão expirada. Entre novamente.", sizeof(gOtaUploadError));
      return;
    }

    String filename = upload.filename;
    filename.toLowerCase();
    if (!filename.endsWith(".bin")) {
      safeStrCopy(gOtaUploadError, "Selecione um arquivo de firmware .bin", sizeof(gOtaUploadError));
      return;
    }

    gOtaUploadAuthorized = true;
    size_t otaSize = upload.totalSize;
    if (otaSize == 0 && gWebServer.hasHeader("X-OTA-Size") && gWebServer.header("X-OTA-Size").length() > 0) {
      otaSize = (size_t)gWebServer.header("X-OTA-Size").toInt();
    }
    gOtaUploadExpected = otaSize;
    if (otaSize < 256 * 1024 || otaSize > 1536 * 1024) {
      safeStrCopy(gOtaUploadError, "Tamanho invalido para OTA N16R8 (limite 1.5 MB)", sizeof(gOtaUploadError));
      gOtaUploadAuthorized = false;
      return;
    }
    if (!Update.begin(otaSize, U_FLASH)) {
      safeStrCopy(gOtaUploadError, Update.errorString(), sizeof(gOtaUploadError));
      gOtaUploadAuthorized = false;
      return;
    }
    gOtaUploadStarted = true;
  } else if (upload.status == UPLOAD_FILE_WRITE) {
    if (!gOtaUploadAuthorized || !gOtaUploadStarted || gOtaUploadError[0] != '\0') return;
    size_t written = Update.write(upload.buf, upload.currentSize);
    gOtaUploadBytes += written;
    if (written != upload.currentSize) {
      safeStrCopy(gOtaUploadError, Update.errorString(), sizeof(gOtaUploadError));
      Update.abort();
      gOtaUploadStarted = false;
    }
  } else if (upload.status == UPLOAD_FILE_END) {
    if (!gOtaUploadAuthorized || !gOtaUploadStarted || gOtaUploadError[0] != '\0') return;
    if (gOtaUploadBytes != gOtaUploadExpected) {
      snprintf(gOtaUploadError, sizeof(gOtaUploadError),
               "Envio incompleto: %u de %u bytes recebidos", (unsigned)gOtaUploadBytes, (unsigned)gOtaUploadExpected);
      Update.abort();
      gOtaUploadStarted = false;
      return;
    }
    if (!Update.end()) {
      safeStrCopy(gOtaUploadError, Update.errorString(), sizeof(gOtaUploadError));
      gOtaUploadStarted = false;
      return;
    }
    gOtaUploadStarted = false;
    gOtaUploadSucceeded = true;
  } else if (upload.status == UPLOAD_FILE_ABORTED) {
    if (gOtaUploadStarted) Update.abort();
    gOtaUploadStarted = false;
    safeStrCopy(gOtaUploadError, "Envio do firmware interrompido", sizeof(gOtaUploadError));
  }
}

inline void handleFirmwareUploadComplete() {
  if (!isAuthenticatedRequest()) {
    sendJsonErr(401, "Sessão expirada. Entre novamente.");
    return;
  }
  if (!requireCsrfHeader()) return;
  if (gOtaUploadError[0] != '\0') {
    sendJsonErr(400, gOtaUploadError);
    return;
  }
  if (!gOtaUploadSucceeded) {
    sendJsonErr(400, "Firmware incompleto ou inválido; o sistema atual foi mantido.");
    return;
  }

  sendJsonOk("\"restarting\":true");
  gPendingReboot = true;
  gPendingRebootMs = millis() + 1500UL;
}
#endif

inline void handleNotFound() {
  if (gApSetupMode) {
    gWebServer.sendHeader("Location", "http://192.168.4.1/", true);
    gWebServer.send(302, "text/plain", "");
  } else {
    addSecurityHeaders();
    gWebServer.send(404, "text/plain", "404 Not Found");
  }
}

inline void setupWebServerRoutes() {
  static const char *headerKeys[] = { "Cookie", "X-Requested-With", "X-OTA-Size" };
  gWebServer.collectHeaders(headerKeys, 3);

  gWebServer.on("/", HTTP_GET, handleRoot);
  gWebServer.on("/app.css", HTTP_GET, handleUiCss);
  gWebServer.on("/theme.css", HTTP_GET, handleUiTheme);
  gWebServer.on("/app.js", HTTP_GET, handleUiJs);
  gWebServer.on("/logo-full.png", HTTP_ANY, handleLogoFull);
  gWebServer.on("/logo-login.png", HTTP_GET, handleLoginLogo);
  gWebServer.on("/logo-icon.png", HTTP_ANY, handleLogoIcon);
  gWebServer.on("/favicon.ico", HTTP_ANY, handleLogoIcon);
  gWebServer.on("/generate_204", HTTP_GET, handleNotFound);
  gWebServer.on("/hotspot-detect.html", HTTP_GET, handleNotFound);
  gWebServer.on("/ncsi.txt", HTTP_GET, handleNotFound);
  gWebServer.on("/connecttest.txt", HTTP_GET, handleNotFound);

  gWebServer.on("/api/status", HTTP_GET, handleApiStatus);
  gWebServer.on("/api/dns/diagnostics.csv", HTTP_GET, handleDohDiagnosticsExport);
  gWebServer.on("/api/setup/account", HTTP_POST, handleSetupAccount);
  gWebServer.on("/api/setup/wifi", HTTP_POST, handleSetupWifi);
  gWebServer.on("/api/setup/finish", HTTP_POST, handleSetupFinish);
  gWebServer.on("/api/login", HTTP_POST, handleLogin);
  gWebServer.on("/api/logout", HTTP_POST, handleLogout);

  gWebServer.on("/api/wifi/scan", HTTP_GET, handleWifiScan);
  gWebServer.on("/api/dashboard", HTTP_GET, handleDashboard);
  gWebServer.on("/api/ipv6/diagnostics", HTTP_GET, handleIpv6Diagnostics);
  gWebServer.on("/api/clients/rename", HTTP_POST, handleRenameClient);
  gWebServer.on("/api/protection", HTTP_POST, handleProtection);
  gWebServer.on("/api/querylog", HTTP_GET, handleQueryLog);

  gWebServer.on("/api/lists", HTTP_GET, handleGetLists);
  gWebServer.on("/api/lists/toggle", HTTP_POST, handleListToggle);
  gWebServer.on("/api/lists/add", HTTP_POST, handleListAdd);
  gWebServer.on("/api/lists/delete", HTTP_POST, handleListDelete);
  gWebServer.on("/api/lists/schedule", HTTP_POST, handleListSchedule);
  gWebServer.on("/api/sync/start", HTTP_POST, handleSyncStart);
  gWebServer.on("/api/sync/status", HTTP_GET, handleSyncStatus);

  gWebServer.on("/api/rules", HTTP_GET, handleGetRules);
  gWebServer.on("/api/parental", HTTP_POST, handleSaveParental);
  gWebServer.on("/api/filters/toggle", HTTP_POST, handleFilterToggle);
  gWebServer.on("/api/filters/check", HTTP_GET, handleFilterCheck);
  gWebServer.on("/api/rules/add", HTTP_POST, handleRuleAdd);
  gWebServer.on("/api/rules/remove", HTTP_POST, handleRuleRemove);
  gWebServer.on("/api/rewrites", HTTP_GET, handleGetRewrites);
  gWebServer.on("/api/rewrites/add", HTTP_POST, handleRewriteAdd);
  gWebServer.on("/api/rewrites/edit", HTTP_POST, handleRewriteEdit);
  gWebServer.on("/api/rewrites/toggle", HTTP_POST, handleRewriteToggle);
  gWebServer.on("/api/rewrites/delete", HTTP_POST, handleRewriteDelete);

  gWebServer.on("/api/settings", HTTP_GET, handleGetSettings);
  gWebServer.on("/api/settings/dns", HTTP_POST, handleSaveDnsSettings);
  gWebServer.on("/api/settings/retention", HTTP_POST, handleSaveRetention);
  gWebServer.on("/api/settings/ap", HTTP_POST, handleSaveApSecurity);
  gWebServer.on("/api/cache/clear", HTTP_POST, handleClearCache);
  gWebServer.on("/api/settings/network", HTTP_POST, handleSaveNetworkSettings);
  gWebServer.on("/api/settings/account", HTTP_POST, handleSaveAccountSettings);

  gWebServer.on("/api/system/reset-stats", HTTP_POST, handleResetStats);
  gWebServer.on("/api/system/reboot", HTTP_POST, handleReboot);
  gWebServer.on("/api/system/factory-reset", HTTP_POST, handleFactoryReset);
#if defined(ADBLOCK_ESP32_ENABLE_OTA)
  gWebServer.on("/api/system/firmware", HTTP_POST, handleFirmwareUploadComplete, handleFirmwareUploadChunk);
#endif

  gWebServer.onNotFound(handleNotFound);
  gWebServer.begin();
}

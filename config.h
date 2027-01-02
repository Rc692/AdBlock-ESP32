#pragma once

#include <Arduino.h>
#include <LittleFS.h>
#include <Preferences.h>
#include <esp_system.h>
#include "fs_persistence.h"

// ============================================================================
// Multi-Board ESP32 Hardware Definitions — AdBlock-ESP32
// Compatible with ESP32, ESP32-C3, ESP32-S2, ESP32-S3, ESP32-C6 (>= 4MB Flash)
// Override any pin via build flags (-DPIN_STATUS_LED=...) if needed.
// ============================================================================
#if defined(CONFIG_IDF_TARGET_ESP32C3)
  #ifndef PIN_STATUS_LED
    #define PIN_STATUS_LED   8   // ESP32-C3 Super Mini built-in blue LED (Active LOW)
  #endif
  #ifndef LED_ACTIVE_LOW
    #define LED_ACTIVE_LOW   1
  #endif
  #ifndef PIN_BOOT_BUTTON
    #define PIN_BOOT_BUTTON  9   // Built-in BOOT button (Active LOW, hold 5s = Factory Reset)
  #endif
#elif defined(CONFIG_IDF_TARGET_ESP32C6)
  #ifndef PIN_STATUS_LED
    #ifdef LED_BUILTIN
      #define PIN_STATUS_LED LED_BUILTIN
    #else
      #define PIN_STATUS_LED 8
    #endif
  #endif
  #ifndef LED_ACTIVE_LOW
    #define LED_ACTIVE_LOW   0
  #endif
  #ifndef PIN_BOOT_BUTTON
    #define PIN_BOOT_BUTTON  9   // Built-in BOOT button on ESP32-C6
  #endif
#elif defined(CONFIG_IDF_TARGET_ESP32S3)
  #ifndef PIN_STATUS_LED
    #ifdef LED_BUILTIN
      #define PIN_STATUS_LED LED_BUILTIN
    #else
      #define PIN_STATUS_LED -1
    #endif
  #endif
  #ifndef LED_ACTIVE_LOW
    #define LED_ACTIVE_LOW   0
  #endif
  #ifndef PIN_BOOT_BUTTON
    #define PIN_BOOT_BUTTON  0   // Built-in BOOT button on ESP32-S3
  #endif
#elif defined(CONFIG_IDF_TARGET_ESP32S2)
  #ifndef PIN_STATUS_LED
    #ifdef LED_BUILTIN
      #define PIN_STATUS_LED LED_BUILTIN
    #else
      #define PIN_STATUS_LED 15  // Common built-in LED on ESP32-S2 Mini / DevKit
    #endif
  #endif
  #ifndef LED_ACTIVE_LOW
    #define LED_ACTIVE_LOW   0
  #endif
  #ifndef PIN_BOOT_BUTTON
    #define PIN_BOOT_BUTTON  0   // Built-in BOOT button on ESP32-S2
  #endif
#else
  // Classic ESP32 (WROOM-32 / DevKit v1 / NodeMCU-32S) and other ESP32 targets
  #ifndef PIN_STATUS_LED
    #ifdef LED_BUILTIN
      #define PIN_STATUS_LED LED_BUILTIN
    #else
      #define PIN_STATUS_LED 2   // Standard built-in blue LED on ESP32 DevKit (Active HIGH)
    #endif
  #endif
  #ifndef LED_ACTIVE_LOW
    #define LED_ACTIVE_LOW   0
  #endif
  #ifndef PIN_BOOT_BUTTON
    #define PIN_BOOT_BUTTON  0   // Built-in BOOT button on ESP32
  #endif
#endif

#if defined(ADBLOCK_ESP32_ENABLE_OTA)
  #define ADBLOCK_FIRMWARE_VERSION "3.3.2"
#else
  #define ADBLOCK_FIRMWARE_VERSION "3.2.0"
#endif

#define MAX_BLOCKLISTS       16
#define MAX_CUSTOM_DOMAINS   160
#define MAX_SESSIONS         4
#define SESSION_TTL_SEC      86400UL // 24 hours

#define MAX_NATIVE_TRACKERS  7
#define MAX_CATEGORIES       4
#define MAX_APPS_GAMES       20

struct BlocklistSource {
  char name[40];
  char url[192];
  bool enabled;
  uint32_t domainCount;
  uint32_t lastUpdated;
};

struct AppConfig {
  // Onboarding & Auth
  bool accountCreated;
  char adminUser[32];
  char passSalt[17];
  char passHash[65];

  // Wi-Fi Station & Network
  bool wifiConfigured;
  char wifiSsid[33];
  char wifiPass[65];
  bool useStaticIp;
  char staticIp[16];
  char gateway[16];
  char subnet[16];
  char hostname[32];

  // ESP32 Access Point (AP) Security
  char apSsid[33];
  char apPass[65];
  bool apHidden;
  bool recoveryApEnabled;

  // DNS Settings (Port 53 Server + DoH Encrypted Upstream or UDP)
  bool protectionEnabled;
  uint32_t pauseUntilEpoch; // Persisted pause duration flag (0 = active)
  uint8_t upstreamMode;     // 0 = DoH (Private HTTPS), 1 = UDP Classic
  char dohUrl1[160];
  char dohUrl2[160];
  char upstream1[16];
  char upstream2[16];
  uint8_t blockMode;        // 0 = Null IP (0.0.0.0 / ::), 1 = NXDOMAIN
  bool cacheEnabled;
  bool blockIPv6Ads;
  int8_t tzOffsetHours;

  // Data Retention (1, 7, 14, 30, 60, 90 days)
  uint16_t retentionDays;

  // Blocklist Sync Settings
  uint8_t autoUpdateMode;   // 0 = Manual, 1 = Daily, 2 = Weekly
  uint32_t lastSyncEpoch;

  // Built-in Filters Bitmasks
  uint16_t nativeTrackersMask;
  uint16_t categoriesMask;
  uint32_t blockedAppsMask;

  // Parental Controls
  uint8_t youtubeRestrictMode; // 0 = Off, 1 = Moderate, 2 = Strict
  bool safeSearchEnabled;
  bool bedtimeEnabled;
  uint8_t bedtimeStartHour;
  uint8_t bedtimeEndHour;

  // Blocklist URLs (up to 16 lists)
  uint8_t listCount;
  BlocklistSource lists[MAX_BLOCKLISTS];
};

// Legacy v3 struct (had MAX_BLOCKLISTS = 14) for zero-data-loss migration!
struct LegacyAppConfigV3 {
  bool accountCreated;
  char adminUser[32];
  char passSalt[17];
  char passHash[65];
  bool wifiConfigured;
  char wifiSsid[33];
  char wifiPass[65];
  bool useStaticIp;
  char staticIp[16];
  char gateway[16];
  char subnet[16];
  char hostname[32];
  char apSsid[33];
  char apPass[65];
  bool apHidden;
  bool recoveryApEnabled;
  bool protectionEnabled;
  uint32_t pauseUntilEpoch;
  uint8_t upstreamMode;
  char dohUrl1[160];
  char dohUrl2[160];
  char upstream1[16];
  char upstream2[16];
  uint8_t blockMode;
  bool cacheEnabled;
  bool blockIPv6Ads;
  int8_t tzOffsetHours;
  uint16_t retentionDays;
  uint8_t autoUpdateMode;
  uint32_t lastSyncEpoch;
  uint16_t nativeTrackersMask;
  uint16_t categoriesMask;
  uint32_t blockedAppsMask;
  uint8_t youtubeRestrictMode;
  bool safeSearchEnabled;
  bool bedtimeEnabled;
  uint8_t bedtimeStartHour;
  uint8_t bedtimeEndHour;
  uint8_t listCount;
  BlocklistSource lists[14];
};

struct AuthSession {
  char token[33];
  uint32_t expiresMs;
  bool active;
};

extern AppConfig gConfig;
extern AppConfig gConfigPersisted;
extern AuthSession gSessions[MAX_SESSIONS];
extern SemaphoreHandle_t gFsMutex;
extern bool gLittleFsReady;
extern int16_t gListLastStatus[MAX_BLOCKLISTS];

// NTP supplies UTC; this configured offset converts it to local time for
// parental schedules and statistics while preserving the existing config size.
inline void configureNtpTimezone() {
  configTime((long)gConfig.tzOffsetHours * 3600L, 0,
             "a.st1.ntp.br", "pool.ntp.org", "time.google.com");
}

// ============================================================================
// Utility & Security Validators
// ============================================================================
inline void appendJsonEscaped(String &out, const char *s) {
  if (!s) return;
  while (*s) {
    char c = *s++;
    switch (c) {
      case '"':  out += "\\\""; break;
      case '\\': out += "\\\\"; break;
      case '\b': out += "\\b"; break;
      case '\f': out += "\\f"; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default:
        if ((uint8_t)c >= 0x20) out += c;
        break;
    }
  }
}

inline void safeStrCopy(char *dst, const char *src, size_t dstSize) {
  if (!dst || dstSize == 0) return;
  if (!src) { dst[0] = '\0'; return; }
  strncpy(dst, src, dstSize - 1);
  dst[dstSize - 1] = '\0';
}

// SSRF Protection: reject local/private/loopback targets for blocklist & DoH URLs
inline bool isSafePublicUrl(const char *url, bool requireHttps) {
  if (!url) return false;
  const char *p = nullptr;
  if (strncmp(url, "https://", 8) == 0) p = url + 8;
  else if (!requireHttps && strncmp(url, "http://", 7) == 0) p = url + 7;
  else return false;

  char host[96];
  size_t i = 0;
  while (p[i] && p[i] != '/' && p[i] != ':' && p[i] != '?' && i < sizeof(host) - 1) {
    char c = p[i];
    if (c >= 'A' && c <= 'Z') c = (char)(c + 32);
    if (c == '@' || c == ' ' || c == '\r' || c == '\n') return false;
    host[i++] = c;
  }
  host[i] = '\0';
  if (i < 3 || strchr(host, '.') == nullptr) return false;
  if (strcmp(host, "localhost") == 0 || strncmp(host, "127.", 4) == 0 ||
      strncmp(host, "10.", 3) == 0 || strncmp(host, "192.168.", 8) == 0 ||
      strncmp(host, "169.254.", 8) == 0 || strncmp(host, "0.", 2) == 0 ||
      host[0] == '[') {
    return false;
  }
  if (strncmp(host, "172.", 4) == 0) {
    int second = atoi(host + 4);
    if (second >= 16 && second <= 31) return false;
  }
  return true;
}

inline bool normalizeDomain(const char *input, char *out, size_t outSize) {
  if (!input || !out || outSize < 4) return false;
  while (*input == ' ' || *input == '\t' || *input == '\r' || *input == '\n') input++;

  size_t len = 0;
  bool hasDot = false;
  while (*input && len < outSize - 1) {
    char c = *input++;
    if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '#' || c == '/' || c == '^' || c == '$') break;
    if (c >= 'A' && c <= 'Z') c = (char)(c + 32);
    if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.') {
      if (c == '.') hasDot = true;
      out[len++] = c;
    } else {
      return false;
    }
  }
  while (len > 0 && out[len - 1] == '.') len--;
  size_t start = 0;
  while (start < len && out[start] == '.') start++;
  if (start > 0) {
    memmove(out, out + start, len - start);
    len -= start;
  }
  out[len] = '\0';

  if (len < 3 || !hasDot) return false;
  if (strcmp(out, "localhost") == 0 || strcmp(out, "localhost.localdomain") == 0) return false;
  if (strcmp(out, "0.0.0.0") == 0 || strcmp(out, "127.0.0.1") == 0) return false;
  bool allDigitsAndDots = true;
  for (size_t i = 0; i < len; i++) {
    if (!((out[i] >= '0' && out[i] <= '9') || out[i] == '.')) {
      allDigitsAndDots = false;
      break;
    }
  }
  if (allDigitsAndDots) return false;
  return true;
}

// ============================================================================
// Crypto: Self-contained RFC 6234 SHA-256 + Constant-time Auth + Rate Limiter
// ============================================================================
inline void generateRandomHex(char *out, size_t numHexChars) {
  static const char hex[] = "0123456789abcdef";
  size_t i = 0;
  while (i < numHexChars) {
    uint32_t r = esp_random();
    for (int b = 0; b < 8 && i < numHexChars; b++, i++) {
      out[i] = hex[(r >> (b * 4)) & 0x0F];
    }
  }
  out[numHexChars] = '\0';
}

inline void sha256Compute(const uint8_t *data, size_t len, uint8_t out[32]) {
  static const uint32_t K[64] = {
    0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
    0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
    0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
    0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
    0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
    0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
    0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
    0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
  };
  auto rotr = [](uint32_t x, uint32_t n) -> uint32_t { return (x >> n) | (x << (32 - n)); };
  uint32_t h[8] = {
    0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,
    0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19
  };
  auto transform = [&](const uint8_t block[64]) {
    uint32_t w[64];
    for (int i = 0; i < 16; i++) {
      w[i] = ((uint32_t)block[i*4] << 24) | ((uint32_t)block[i*4+1] << 16) |
             ((uint32_t)block[i*4+2] << 8) | (uint32_t)block[i*4+3];
    }
    for (int i = 16; i < 64; i++) {
      uint32_t s0 = rotr(w[i-15], 7) ^ rotr(w[i-15], 18) ^ (w[i-15] >> 3);
      uint32_t s1 = rotr(w[i-2], 17) ^ rotr(w[i-2], 19) ^ (w[i-2] >> 10);
      w[i] = w[i-16] + s0 + w[i-7] + s1;
    }
    uint32_t a=h[0], b=h[1], c=h[2], d=h[3], e=h[4], f=h[5], g=h[6], hh=h[7];
    for (int i = 0; i < 64; i++) {
      uint32_t S1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
      uint32_t ch = (e & f) ^ ((~e) & g);
      uint32_t temp1 = hh + S1 + ch + K[i] + w[i];
      uint32_t S0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
      uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
      uint32_t temp2 = S0 + maj;
      hh=g; g=f; f=e; e=d+temp1; d=c; c=b; b=a; a=temp1+temp2;
    }
    h[0]+=a; h[1]+=b; h[2]+=c; h[3]+=d; h[4]+=e; h[5]+=f; h[6]+=g; h[7]+=hh;
  };

  size_t pos = 0;
  while (len - pos >= 64) { transform(data + pos); pos += 64; }
  uint8_t pad[128];
  memset(pad, 0, sizeof(pad));
  size_t rem = len - pos;
  if (rem > 0) memcpy(pad, data + pos, rem);
  pad[rem] = 0x80;
  size_t totalPad = (rem < 56) ? 64 : 128;
  uint64_t bitLen = (uint64_t)len * 8ULL;
  for (int i = 0; i < 8; i++) pad[totalPad - 1 - i] = (uint8_t)((bitLen >> (i * 8)) & 0xFF);
  transform(pad);
  if (totalPad == 128) transform(pad + 64);

  for (int i = 0; i < 8; i++) {
    out[i*4]   = (uint8_t)(h[i] >> 24);
    out[i*4+1] = (uint8_t)(h[i] >> 16);
    out[i*4+2] = (uint8_t)(h[i] >> 8);
    out[i*4+3] = (uint8_t)(h[i]);
  }
}

inline void computeSaltedSha256(const char *salt, const char *password, char *outHex65) {
  uint8_t hash[32];
  String combined;
  combined.reserve(96);
  combined = salt; combined += ":"; combined += password;
  sha256Compute((const uint8_t *)combined.c_str(), combined.length(), hash);
  static const char hex[] = "0123456789abcdef";
  for (int i = 0; i < 32; i++) {
    outHex65[i * 2]     = hex[(hash[i] >> 4) & 0x0F];
    outHex65[i * 2 + 1] = hex[hash[i] & 0x0F];
  }
  outHex65[64] = '\0';
}

inline bool verifyPassword(const char *user, const char *pass) {
  if (!gConfig.accountCreated) return false;
  if (strcmp(user, gConfig.adminUser) != 0) return false;
  char calc[65];
  computeSaltedSha256(gConfig.passSalt, pass, calc);
  uint8_t diff = 0;
  for (int i = 0; i < 64; i++) diff |= (uint8_t)(calc[i] ^ gConfig.passHash[i]);
  return diff == 0;
}

inline void setAdminCredentials(const char *user, const char *pass) {
  safeStrCopy(gConfig.adminUser, user, sizeof(gConfig.adminUser));
  generateRandomHex(gConfig.passSalt, 16);
  computeSaltedSha256(gConfig.passSalt, pass, gConfig.passHash);
  gConfig.accountCreated = true;
}

inline String createSessionToken() {
  uint32_t now = millis();
  int slot = 0;
  uint32_t oldest = UINT32_MAX;
  for (int i = 0; i < MAX_SESSIONS; i++) {
    if (!gSessions[i].active || (int32_t)(now - gSessions[i].expiresMs) >= 0) { slot = i; break; }
    if (gSessions[i].expiresMs < oldest) { oldest = gSessions[i].expiresMs; slot = i; }
  }
  generateRandomHex(gSessions[slot].token, 32);
  gSessions[slot].expiresMs = now + (SESSION_TTL_SEC * 1000UL);
  gSessions[slot].active = true;
  return String(gSessions[slot].token);
}

inline bool isSessionValid(const String &token) {
  if (token.length() != 32) return false;
  uint32_t now = millis();
  for (int i = 0; i < MAX_SESSIONS; i++) {
    if (gSessions[i].active && (int32_t)(now - gSessions[i].expiresMs) < 0) {
      if (token.equals(gSessions[i].token)) {
        gSessions[i].expiresMs = now + (SESSION_TTL_SEC * 1000UL);
        return true;
      }
    }
  }
  return false;
}

inline void invalidateSession(const String &token) {
  for (int i = 0; i < MAX_SESSIONS; i++) {
    if (gSessions[i].active && token.equals(gSessions[i].token)) {
      gSessions[i].active = false;
      gSessions[i].token[0] = '\0';
    }
  }
}

inline void invalidateAllSessions() {
  for (int i = 0; i < MAX_SESSIONS; i++) {
    gSessions[i].active = false;
    gSessions[i].token[0] = '\0';
  }
}

// ============================================================================
// Default Curated Blocklists (100% Official AdGuard Home HostlistsRegistry)
// ============================================================================
inline void loadDefaultBlocklists() {
  gConfig.listCount = 2;

  safeStrCopy(gConfig.lists[0].name, "URLHaus Malware", sizeof(gConfig.lists[0].name));
  safeStrCopy(gConfig.lists[0].url, "https://adguardteam.github.io/HostlistsRegistry/assets/filter_11.txt", sizeof(gConfig.lists[0].url));
  gConfig.lists[0].enabled = true;

  safeStrCopy(gConfig.lists[1].name, "AdGuard DNS Filter", sizeof(gConfig.lists[1].name));
  safeStrCopy(gConfig.lists[1].url, "https://adguardteam.github.io/HostlistsRegistry/assets/filter_1.txt", sizeof(gConfig.lists[1].url));
  gConfig.lists[1].enabled = true;

  for (uint8_t i = 0; i < gConfig.listCount; i++) {
    gConfig.lists[i].domainCount = 0;
    gConfig.lists[i].lastUpdated = 0;
    gListLastStatus[i] = 0;
  }
}

inline void resetConfigDefaults() {
  memset(&gConfig, 0, sizeof(gConfig));
  memset(gListLastStatus, 0, sizeof(gListLastStatus));
  gConfig.accountCreated = false;
  gConfig.wifiConfigured = false;
  gConfig.useStaticIp = false;
  safeStrCopy(gConfig.staticIp, "192.168.1.53", sizeof(gConfig.staticIp));
  safeStrCopy(gConfig.gateway, "192.168.1.1", sizeof(gConfig.gateway));
  safeStrCopy(gConfig.subnet, "255.255.255.0", sizeof(gConfig.subnet));
  safeStrCopy(gConfig.hostname, "adblock-esp32", sizeof(gConfig.hostname));

  safeStrCopy(gConfig.apSsid, "AdBlock-ESP32-Setup", sizeof(gConfig.apSsid));
  gConfig.apPass[0] = '\0';
  gConfig.apHidden = false;
  gConfig.recoveryApEnabled = true;

  gConfig.protectionEnabled = true;
  gConfig.pauseUntilEpoch = 0;
  gConfig.upstreamMode = 0; // DoH Private HTTPS
  safeStrCopy(gConfig.dohUrl1, "https://dns.google/dns-query", sizeof(gConfig.dohUrl1));
  safeStrCopy(gConfig.dohUrl2, "https://unfiltered.adguard-dns.com/dns-query", sizeof(gConfig.dohUrl2));
  safeStrCopy(gConfig.upstream1, "1.1.1.1", sizeof(gConfig.upstream1));
  safeStrCopy(gConfig.upstream2, "9.9.9.9", sizeof(gConfig.upstream2));
  gConfig.blockMode = 0;
  gConfig.cacheEnabled = true;
  gConfig.blockIPv6Ads = true;
  gConfig.tzOffsetHours = -3;

  gConfig.retentionDays = 30;
  gConfig.autoUpdateMode = 1;
  gConfig.lastSyncEpoch = 0;
  gConfig.nativeTrackersMask = 0;
  gConfig.categoriesMask = 0;
  gConfig.blockedAppsMask = 0;

  gConfig.youtubeRestrictMode = 0;
  gConfig.safeSearchEnabled = false;
  gConfig.bedtimeEnabled = false;
  gConfig.bedtimeStartHour = 22;
  gConfig.bedtimeEndHour = 7;

  loadDefaultBlocklists();
  gConfigPersisted = gConfig;
}

// ============================================================================
// Persistence: Config saved in LittleFS (/config.bin) with v3 -> v4 migration
// ============================================================================
static const uint32_t CONFIG_MAGIC = 0x4D534802;
static const uint16_t CONFIG_VERSION = 7;

struct ConfigFileHeader {
  uint32_t magic;
  uint16_t version;
  uint16_t payloadSize;
};

inline bool saveConfig() {
  if (!gLittleFsReady) { gConfig = gConfigPersisted; return false; }
  if (gFsMutex) xSemaphoreTake(gFsMutex, portMAX_DELAY);
  ConfigFileHeader hdr = { CONFIG_MAGIC, CONFIG_VERSION, (uint16_t)sizeof(AppConfig) };
  bool ok = FsPersistence::replace(LittleFS, "/config.bin", "/config.tmp", "/config.bak",
    [&](File &f, uint32_t &hash, size_t &size) {
      return FsPersistence::writeBytes(f, (const uint8_t *)&hdr, sizeof(hdr), hash, size) &&
             FsPersistence::writeBytes(f, (const uint8_t *)&gConfig, sizeof(gConfig), hash, size);
    });
  if (ok) gConfigPersisted = gConfig;
  else gConfig = gConfigPersisted;
  if (gFsMutex) xSemaphoreGive(gFsMutex);
  return ok;
}

inline bool validConfigFile(const char *path) {
  File f = LittleFS.open(path, "r");
  if (!f) return false;
  ConfigFileHeader hdr;
  bool ok = f.read((uint8_t *)&hdr, sizeof(hdr)) == sizeof(hdr) && hdr.magic == CONFIG_MAGIC;
  if (ok) {
    size_t expected = sizeof(hdr) + hdr.payloadSize;
    ok = f.size() == expected &&
         ((hdr.version == 3 && hdr.payloadSize == sizeof(LegacyAppConfigV3)) ||
          (hdr.version >= 4 && hdr.version <= CONFIG_VERSION && hdr.payloadSize == sizeof(AppConfig)));
  }
  f.close();
  return ok;
}

inline bool loadConfig() {
  resetConfigDefaults();
  if (!gLittleFsReady) return false;
  if (gFsMutex) xSemaphoreTake(gFsMutex, portMAX_DELAY);
  FsPersistence::recoverWith(LittleFS, "/config.bin", "/config.tmp", "/config.bak", validConfigFile);
  if (!LittleFS.exists("/config.bin")) {
    if (gFsMutex) xSemaphoreGive(gFsMutex);
    return false;
  }
  File f = LittleFS.open("/config.bin", "r");
  if (!f) {
    if (gFsMutex) xSemaphoreGive(gFsMutex);
    return false;
  }
  ConfigFileHeader hdr;
  if (f.read((uint8_t *)&hdr, sizeof(hdr)) != sizeof(hdr) || hdr.magic != CONFIG_MAGIC) {
    f.close();
    if (gFsMutex) xSemaphoreGive(gFsMutex);
    return false;
  }

  bool needsSave = false;
  if (hdr.version == 3 && hdr.payloadSize == sizeof(LegacyAppConfigV3)) {
    // Seamless upgrade preserving account, Wi-Fi, Static IP & rules!
    LegacyAppConfigV3 *old = new LegacyAppConfigV3();
    if (old && f.read((uint8_t *)old, sizeof(LegacyAppConfigV3)) == sizeof(LegacyAppConfigV3)) {
      gConfig.accountCreated = old->accountCreated;
      safeStrCopy(gConfig.adminUser, old->adminUser, sizeof(gConfig.adminUser));
      safeStrCopy(gConfig.passSalt, old->passSalt, sizeof(gConfig.passSalt));
      safeStrCopy(gConfig.passHash, old->passHash, sizeof(gConfig.passHash));
      gConfig.wifiConfigured = old->wifiConfigured;
      safeStrCopy(gConfig.wifiSsid, old->wifiSsid, sizeof(gConfig.wifiSsid));
      safeStrCopy(gConfig.wifiPass, old->wifiPass, sizeof(gConfig.wifiPass));
      gConfig.useStaticIp = old->useStaticIp;
      safeStrCopy(gConfig.staticIp, old->staticIp, sizeof(gConfig.staticIp));
      safeStrCopy(gConfig.gateway, old->gateway, sizeof(gConfig.gateway));
      safeStrCopy(gConfig.subnet, old->subnet, sizeof(gConfig.subnet));
      safeStrCopy(gConfig.hostname, old->hostname, sizeof(gConfig.hostname));
      safeStrCopy(gConfig.apSsid, old->apSsid, sizeof(gConfig.apSsid));
      safeStrCopy(gConfig.apPass, old->apPass, sizeof(gConfig.apPass));
      gConfig.apHidden = old->apHidden;
      gConfig.recoveryApEnabled = old->recoveryApEnabled;
      gConfig.protectionEnabled = old->protectionEnabled;
      gConfig.pauseUntilEpoch = 0; // Always start unpaused on boot
      gConfig.upstreamMode = old->upstreamMode;
      safeStrCopy(gConfig.dohUrl1, old->dohUrl1, sizeof(gConfig.dohUrl1));
      safeStrCopy(gConfig.dohUrl2, old->dohUrl2, sizeof(gConfig.dohUrl2));
      safeStrCopy(gConfig.upstream1, old->upstream1, sizeof(gConfig.upstream1));
      safeStrCopy(gConfig.upstream2, old->upstream2, sizeof(gConfig.upstream2));
      gConfig.blockMode = old->blockMode;
      gConfig.cacheEnabled = old->cacheEnabled;
      gConfig.blockIPv6Ads = old->blockIPv6Ads;
      gConfig.tzOffsetHours = old->tzOffsetHours;
      gConfig.retentionDays = old->retentionDays;
      gConfig.autoUpdateMode = old->autoUpdateMode;
      gConfig.lastSyncEpoch = old->lastSyncEpoch;
      gConfig.nativeTrackersMask = old->nativeTrackersMask;
      gConfig.categoriesMask = old->categoriesMask;
      gConfig.blockedAppsMask = old->blockedAppsMask;
      gConfig.youtubeRestrictMode = old->youtubeRestrictMode;
      gConfig.safeSearchEnabled = old->safeSearchEnabled;
      gConfig.bedtimeEnabled = old->bedtimeEnabled;
      gConfig.bedtimeStartHour = old->bedtimeStartHour;
      gConfig.bedtimeEndHour = old->bedtimeEndHour;
      gConfig.listCount = (old->listCount <= 14) ? old->listCount : 14;
      for (uint8_t i = 0; i < gConfig.listCount; i++) gConfig.lists[i] = old->lists[i];
      // Add official AdGuard DNS Filter if not already present and space permits
      bool hasAdguard = false;
      for (uint8_t i = 0; i < gConfig.listCount; i++) {
        if (strstr(gConfig.lists[i].url, "HostlistsRegistry/assets/filter_1.txt")) hasAdguard = true;
      }
      if (!hasAdguard && gConfig.listCount < MAX_BLOCKLISTS) {
        safeStrCopy(gConfig.lists[gConfig.listCount].name, "AdGuard DNS Filter (Oficial)", sizeof(gConfig.lists[0].name));
        safeStrCopy(gConfig.lists[gConfig.listCount].url, "https://adguardteam.github.io/HostlistsRegistry/assets/filter_1.txt", sizeof(gConfig.lists[0].url));
        gConfig.lists[gConfig.listCount].enabled = true;
        gConfig.lists[gConfig.listCount].domainCount = 0;
        gConfig.lists[gConfig.listCount].lastUpdated = 0;
        gConfig.listCount++;
      }
      needsSave = true;
    }
    delete old;
    f.close();
    if (gFsMutex) xSemaphoreGive(gFsMutex);
  } else if ((hdr.version >= 4 && hdr.version <= CONFIG_VERSION) && hdr.payloadSize == sizeof(AppConfig)) {
    size_t rd = f.read((uint8_t *)&gConfig, sizeof(AppConfig));
    f.close();
    if (gFsMutex) xSemaphoreGive(gFsMutex);
    if (rd != sizeof(AppConfig)) {
      resetConfigDefaults();
      return false;
    }
    if (hdr.version < CONFIG_VERSION) {
      // Upgrade v4/v5/v6 -> v7: URLHaus Malware first + AdGuard DNS Filter + incremental auto-sync
      loadDefaultBlocklists();
      if (gConfig.autoUpdateMode == 0) gConfig.autoUpdateMode = 1;
      gConfig.lastSyncEpoch = 0;
      needsSave = true;
    }
  } else {
    f.close();
    if (gFsMutex) xSemaphoreGive(gFsMutex);
    return false;
  }

  gConfigPersisted = gConfig;
  // Smooth rebrand of default hostnames/AP SSID if user kept the old defaults
  if (strcmp(gConfig.hostname, "microshield") == 0 || gConfig.hostname[0] == '\0') {
    safeStrCopy(gConfig.hostname, "adblock-esp32", sizeof(gConfig.hostname));
    needsSave = true;
  }
  if (strcmp(gConfig.apSsid, "MicroShield-Setup") == 0 || gConfig.apSsid[0] == '\0') {
    safeStrCopy(gConfig.apSsid, "AdBlock-ESP32-Setup", sizeof(gConfig.apSsid));
    needsSave = true;
  }
  if (gConfig.listCount > MAX_BLOCKLISTS) gConfig.listCount = MAX_BLOCKLISTS;
  if (gConfig.upstream1[0] == '\0') safeStrCopy(gConfig.upstream1, "1.1.1.1", sizeof(gConfig.upstream1));
  if (gConfig.upstream2[0] == '\0') safeStrCopy(gConfig.upstream2, "9.9.9.9", sizeof(gConfig.upstream2));
  if (gConfig.dohUrl1[0] == '\0') safeStrCopy(gConfig.dohUrl1, "https://dns.google/dns-query", sizeof(gConfig.dohUrl1));
  // Quad9 retired DoH over HTTP/1.1; this firmware's DoH client uses HTTP/1.1.
  if (strstr(gConfig.dohUrl1, "quad9.net") != nullptr) {
    safeStrCopy(gConfig.dohUrl1, "https://dns.google/dns-query", sizeof(gConfig.dohUrl1));
    needsSave = true;
  }
  if (strstr(gConfig.dohUrl2, "quad9.net") != nullptr) {
    safeStrCopy(gConfig.dohUrl1, "https://dns.google/dns-query", sizeof(gConfig.dohUrl1));
    safeStrCopy(gConfig.dohUrl2, "https://unfiltered.adguard-dns.com/dns-query", sizeof(gConfig.dohUrl2));
    needsSave = true;
  }
  if ((strcmp(gConfig.dohUrl1, "https://dns.google/dns-query") == 0 ||
       strcmp(gConfig.dohUrl1, "https://cloudflare-dns.com/dns-query") == 0) &&
      strcmp(gConfig.dohUrl2, "https://dns.adguard-dns.com/dns-query") == 0) {
    safeStrCopy(gConfig.dohUrl2, "https://unfiltered.adguard-dns.com/dns-query", sizeof(gConfig.dohUrl2));
    needsSave = true;
  }
  if (gConfig.retentionDays == 0) gConfig.retentionDays = 30;
  if (gConfig.bedtimeStartHour > 23) gConfig.bedtimeStartHour = 22;
  if (gConfig.bedtimeEndHour > 23) gConfig.bedtimeEndHour = 7;
  gConfig.pauseUntilEpoch = 0;

  if (needsSave && !saveConfig()) Serial.println("[FS] Falha ao persistir migracao de configuracao; arquivo anterior preservado.");
  return true;
}

inline bool factoryResetSystem() {
  if (!gLittleFsReady) return false;
  if (gFsMutex) xSemaphoreTake(gFsMutex, portMAX_DELAY);
  bool formatted = LittleFS.format();
  if (gFsMutex) xSemaphoreGive(gFsMutex);
  if (!formatted) return false;
  resetConfigDefaults();
  if (!saveConfig()) return false;
  invalidateAllSessions();
  return true;
}

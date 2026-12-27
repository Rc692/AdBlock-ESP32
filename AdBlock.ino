/*
 * ============================================================================
 * AdBlock-ESP32 (AdBlock-ESP32) — Multi-Board ESP32 Home DNS AdBlocker & Privacy
 * ============================================================================
 * - Clean Green (#70ac76) & White Web Interface inspired by AdGuard Home
 * - Port 53 DNS Server with Encrypted DNS-over-HTTPS (DoH) Upstream
 * - 64-bit Hash Engine (FNV-1a) + 16 KB RAM Bloom Filter (AdGuard & HaGeZi)
 * - Parental Controls (YouTube Restricted Mode, SafeSearch, Bedtime, Categories,
 *   Apps & Games), Native OS Trackers, Device Name Discovery & Data Retention
 * - Compatible with ESP32, ESP32-C3, ESP32-S2, ESP32-S3, ESP32-C6 (>= 4MB Flash)
 *
 * External libraries required: NONE (uses official ESP32 Arduino Core only)
 * Required Arduino IDE settings:
 *   - Board: Any ESP32 / ESP32-C3 / ESP32-S2 / ESP32-S3 / ESP32-C6 (>= 4MB Flash)
 *   - USB CDC On Boot: Enabled (for native USB chips: C3 / S2 / S3 / C6)
 *   - Generic builds: No OTA. ESP32-S3 N16R8 build uses dual 1.5MB OTA slots.
 * ============================================================================
 */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <ESPmDNS.h>
#include <time.h>
#include <esp_task_wdt.h>
#if defined(ADBLOCK_ESP32_ENABLE_OTA)
#include <esp_ota_ops.h>
#endif

#include "config.h"
#include "stats.h"
#include "hash_engine.h"
#include "dns_server.h"
#include "web_ui.h"
#include "web_server.h"

// ============================================================================
// Global Instances
// ============================================================================
AppConfig gConfig;
AuthSession gSessions[MAX_SESSIONS];
SemaphoreHandle_t gFsMutex = nullptr;
int16_t gListLastStatus[MAX_BLOCKLISTS] = {0};

StatsEngine gStats;
HashEngine gHashEngine;
AdBlockDnsServer gDnsServer;
WebServer gWebServer(80);

bool gApSetupMode = false;
bool gPendingFinishSetup = false;
uint32_t gPendingFinishMs = 0;
bool gPendingReboot = false;
uint32_t gPendingRebootMs = 0;

static uint32_t gOtaStabilizeUntilMs = 0;
static bool gOtaValidationCompleted = false;
static uint32_t gLastWifiCheckMs = 0;
static uint32_t gWifiDisconnectedSinceMs = 0;
static bool gRecoveryApStarted = false;
static bool gStaticIpRecoveryRequired = false;
static uint32_t gBootBtnPressStartMs = 0;
static uint32_t gLedOffAtMs = 0;
static uint32_t gLastAutoSyncCheckMs = 0;
static uint32_t gAutoBootSyncAtMs = 0;

// ============================================================================
// LED & Sync Lifecycle Helpers
// ============================================================================
inline void initStatusLed() {
#ifdef PIN_STATUS_LED
  int pin = (int)PIN_STATUS_LED;
  if (pin >= 0) {
  #ifdef SOC_GPIO_PIN_COUNT
    if (pin < SOC_GPIO_PIN_COUNT) pinMode(pin, OUTPUT);
  #else
    pinMode(pin, OUTPUT);
  #endif
  }
#endif
}

inline void setLed(bool on) {
#ifdef PIN_STATUS_LED
  int pin = (int)PIN_STATUS_LED;
  if (pin >= 0) {
  #if LED_ACTIVE_LOW
    digitalWrite(pin, on ? LOW : HIGH);
  #else
    digitalWrite(pin, on ? HIGH : LOW);
  #endif
  }
#else
  (void)on;
#endif
}

void onHashSyncLifecycle(bool starting) {
  // Release persistent DoH TLS socket during GitHub HTTPS list download so ESP32-C3 keeps >100KB heap!
  gDnsServer.pauseDoHForSync(starting);
}

bool isDohTlsReleased() {
  return gDnsServer.isDohTlsFree();
}

// Guarantee ESP32's own outbound DNS (for GitHub & DoH host resolution) NEVER loops back to itself
// even when the home router assigns the ESP32's IP (e.g. 192.168.1.53) as DHCP DNS!
void enforceSafeOutboundDns() {
  IPAddress d1, d2;
  if (!d1.fromString(gConfig.upstream1)) d1 = IPAddress(1, 1, 1, 1);
  if (!d2.fromString(gConfig.upstream2)) d2 = IPAddress(9, 9, 9, 9);
  if (d1 == WiFi.localIP()) d1 = IPAddress(1, 1, 1, 1);
  if (d2 == WiFi.localIP()) d2 = IPAddress(9, 9, 9, 9);
  WiFi.setDNS(d1, d2);
}

void initHardwareWatchdog() {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
  esp_task_wdt_config_t wdtCfg = {
    .timeout_ms = 30000,
    .idle_core_mask = 0,
    .trigger_panic = true
  };
  esp_task_wdt_reconfigure(&wdtCfg);
  esp_task_wdt_add(NULL);
#else
  esp_task_wdt_init(30, true);
  esp_task_wdt_add(NULL);
#endif
}

// Hardware profile diagnostics. This is intentionally observational: PSRAM is
// reported when present, but no existing allocation is moved to it yet.
void logHardwareMemoryProfile() {
  const size_t psramSize = ESP.getPsramSize();
  const size_t psramFree = ESP.getFreePsram();
  Serial.printf("[MEM] Flash chip: %u B | sketch: %u B | heap livre: %u B | heap minimo: %u B\n",
                (unsigned)ESP.getFlashChipSize(),
                (unsigned)ESP.getSketchSize(),
                (unsigned)ESP.getFreeHeap(),
                (unsigned)ESP.getMinFreeHeap());
  Serial.printf("[MEM] PSRAM: %s | total: %u B | livre: %u B\n",
                psramSize > 0 ? "detectada" : "nao detectada",
                (unsigned)psramSize,
                (unsigned)psramFree);
}

// Start AP using user's custom SSID, WPA2 password (if set) and Hidden SSID option
void startSecuredSoftAp(const char *fallbackSsid) {
  const char *ssid = (gConfig.apSsid[0] != '\0') ? gConfig.apSsid : fallbackSsid;
  const char *pass = (strlen(gConfig.apPass) >= 8) ? gConfig.apPass : nullptr;
  int hidden = gConfig.apHidden ? 1 : 0;

  WiFi.softAPConfig(IPAddress(192, 168, 4, 1), IPAddress(192, 168, 4, 1), IPAddress(255, 255, 255, 0));
  WiFi.softAP(ssid, pass, 1, hidden, 4);
  Serial.printf("[AP] Rede '%s' ativa | Protegida: %s | Oculta: %s -> http://192.168.4.1\n",
                ssid, pass ? "WPA2" : "Aberta", hidden ? "Sim" : "Nao");
}

// ============================================================================
// Network Modes
// ============================================================================
void startSetupApMode() {
  gApSetupMode = true;
  WiFi.mode(WIFI_AP);
  WiFi.setSleep(false);
  startSecuredSoftAp("AdBlock-ESP32-Setup");
  gDnsServer.begin(true, IPAddress(192, 168, 4, 1));
}

void startHomeNetworkServices(bool preserveRecoveryAp = false) {
  gApSetupMode = false;
  gWifiDisconnectedSinceMs = 0;

  if (!preserveRecoveryAp) {
    gRecoveryApStarted = false;
    gStaticIpRecoveryRequired = false;
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_STA);
  }
  WiFi.setSleep(false);
  enforceSafeOutboundDns();

  if (MDNS.begin(gConfig.hostname)) {
    MDNS.addService("http", "tcp", 80);
    Serial.printf("[NET] mDNS ativo: http://%s.local\n", gConfig.hostname);
  }

  configureNtpTimezone();

  // Start production DNS Server on Port 53 (with DoH encrypted upstream)
  gDnsServer.begin(false);

  Serial.printf("[NET] AdBlock-ESP32 online! Painel & DNS (Porta 53): http://%s\n", WiFi.localIP().toString().c_str());
  Serial.printf("[DNS] Modo: %s | Hashes: %lu | RAM livre: %lu B\n",
                gConfig.upstreamMode == 0 ? "DoH (HTTPS Privado)" : "UDP 53",
                (unsigned long)gHashEngine.totalHashes, (unsigned long)ESP.getFreeHeap());

  if (gHashEngine.totalHashes == 0 || gConfig.lastSyncEpoch == 0) {
    gAutoBootSyncAtMs = millis() + 4000UL;
  }
}

bool waitForStationIp(uint32_t timeoutMs) {
  uint32_t start = millis();
  while ((WiFi.status() != WL_CONNECTED || WiFi.localIP() == IPAddress(0, 0, 0, 0)) &&
         (millis() - start) < timeoutMs) {
    setLed(((millis() / 250) % 2) == 0);
    esp_task_wdt_reset();
    delay(100);
  }
  setLed(false);
  return WiFi.status() == WL_CONNECTED && WiFi.localIP() != IPAddress(0, 0, 0, 0);
}

bool addressInSubnet(const IPAddress &address, const IPAddress &network, const IPAddress &mask) {
  for (uint8_t i = 0; i < 4; i++) {
    if ((address[i] & mask[i]) != (network[i] & mask[i])) return false;
  }
  return true;
}

bool staticNetworkMatchesDhcp(const IPAddress &staticIp, const IPAddress &staticGateway,
                              const IPAddress &staticSubnet) {
  IPAddress dhcpIp = WiFi.localIP();
  IPAddress dhcpGateway = WiFi.gatewayIP();
  IPAddress dhcpSubnet = WiFi.subnetMask();
  return dhcpIp != IPAddress(0, 0, 0, 0) &&
         dhcpGateway != IPAddress(0, 0, 0, 0) &&
         staticGateway == dhcpGateway &&
         staticSubnet == dhcpSubnet &&
         staticIp != dhcpIp &&
         addressInSubnet(staticIp, dhcpIp, dhcpSubnet) &&
         addressInSubnet(staticGateway, dhcpIp, dhcpSubnet);
}

bool connectStationWifi(uint32_t timeoutMs) {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);
  WiFi.setHostname(gConfig.hostname);

  if (gConfig.useStaticIp) {
    IPAddress sip, sgw, ssn, dns1;
    if (!sip.fromString(gConfig.staticIp) || !sgw.fromString(gConfig.gateway) ||
        !ssn.fromString(gConfig.subnet)) {
      Serial.println("[WIFI] Configuracao de IP fixo invalida; usando DHCP e modo de recuperacao.");
      gStaticIpRecoveryRequired = true;
      WiFi.config(INADDR_NONE, INADDR_NONE, INADDR_NONE);
      WiFi.begin(gConfig.wifiSsid, gConfig.wifiPass);
      bool connected = waitForStationIp(timeoutMs);
      if (!connected) gStaticIpRecoveryRequired = false;
      return connected;
    }

    if (!dns1.fromString(gConfig.upstream1)) dns1 = IPAddress(1, 1, 1, 1);

    Serial.printf("[WIFI] Validando IP fixo '%s' com DHCP...\n", gConfig.staticIp);
    WiFi.config(INADDR_NONE, INADDR_NONE, INADDR_NONE);
    WiFi.begin(gConfig.wifiSsid, gConfig.wifiPass);
    uint32_t dhcpProbeTimeout = timeoutMs < 8000UL ? timeoutMs : 8000UL;
    if (waitForStationIp(dhcpProbeTimeout)) {
      if (!staticNetworkMatchesDhcp(sip, sgw, ssn)) {
        gStaticIpRecoveryRequired = true;
        Serial.printf("[WIFI] IP fixo '%s' nao corresponde a rede atual (gateway DHCP: %s). Usando DHCP para recuperacao.\n",
                      gConfig.staticIp, WiFi.gatewayIP().toString().c_str());
        return true;
      }

      WiFi.disconnect(false);
      delay(100);
      if (WiFi.config(sip, sgw, ssn, dns1)) {
        WiFi.begin(gConfig.wifiSsid, gConfig.wifiPass);
        if (waitForStationIp(timeoutMs) && WiFi.localIP() == sip) return true;
      }

      Serial.println("[WIFI] IP fixo nao iniciou corretamente; voltando para DHCP e modo de recuperacao.");
      WiFi.disconnect(false);
      delay(100);
      WiFi.config(INADDR_NONE, INADDR_NONE, INADDR_NONE);
      WiFi.begin(gConfig.wifiSsid, gConfig.wifiPass);
      if (waitForStationIp(timeoutMs)) {
        gStaticIpRecoveryRequired = true;
        return true;
      }
      return false;
    }

    Serial.println("[WIFI] DHCP sem resposta; tentando IP fixo salvo.");
    WiFi.disconnect(false);
    delay(100);
    if (!WiFi.config(sip, sgw, ssn, dns1)) {
      Serial.println("[WIFI] Falha ao aplicar configuracao de IP fixo.");
      return false;
    }
    WiFi.begin(gConfig.wifiSsid, gConfig.wifiPass);
    return waitForStationIp(timeoutMs);
  }

  Serial.printf("[WIFI] Conectando em '%s'...\n", gConfig.wifiSsid);
  WiFi.config(INADDR_NONE, INADDR_NONE, INADDR_NONE);
  WiFi.begin(gConfig.wifiSsid, gConfig.wifiPass);
  return waitForStationIp(timeoutMs);
}

// ============================================================================
// Setup
// ============================================================================
void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.printf("\n=== AdBlock-ESP32 — %s DNS AdBlock & Privacidade (reset=%d) ===\n",
                ESP.getChipModel(), (int)esp_reset_reason());

  initStatusLed();
  if ((int)PIN_BOOT_BUTTON >= 0) pinMode(PIN_BOOT_BUTTON, INPUT_PULLUP);
  setLed(true);

  gFsMutex = xSemaphoreCreateMutex();
  memset(gSessions, 0, sizeof(gSessions));

  if (!LittleFS.begin(true)) {
    Serial.println("[FS] Erro ao montar LittleFS, formatando...");
    LittleFS.format();
    LittleFS.begin(true);
  }
  loadConfig();
  gStats.begin();
  gHashEngine.begin(onHashSyncLifecycle, isDohTlsReleased);
  logHardwareMemoryProfile();
  Serial.printf("[FS] LittleFS: %u / %u bytes usados\n",
                (unsigned)LittleFS.usedBytes(), (unsigned)LittleFS.totalBytes());

  initHardwareWatchdog();

  if (!gConfig.accountCreated || !gConfig.wifiConfigured || gConfig.wifiSsid[0] == '\0') {
    startSetupApMode();
  } else {
    if (connectStationWifi(18000UL)) {
      if (gStaticIpRecoveryRequired) {
        Serial.println("[WIFI] Configuracao de rede precisa de ajuste. Acesse o AP de recuperacao em http://192.168.4.1.");
        if (gConfig.recoveryApEnabled) {
          gRecoveryApStarted = true;
          WiFi.mode(WIFI_AP_STA);
          startSecuredSoftAp("AdBlock-ESP32-Recovery");
        }
        startHomeNetworkServices(true);
      } else {
        startHomeNetworkServices();
      }
    } else {
      Serial.println("[WIFI] Roteador indisponivel no boot. Tentando reconectar em segundo plano...");
      gWifiDisconnectedSinceMs = millis();
      gDnsServer.begin(false);
    }
  }

  setupWebServerRoutes();
#if defined(ADBLOCK_ESP32_ENABLE_OTA)
  const esp_partition_t *runningPartition = esp_ota_get_running_partition();
  esp_ota_img_states_t otaState;
  if (runningPartition &&
      esp_ota_get_state_partition(runningPartition, &otaState) == ESP_OK &&
      otaState == ESP_OTA_IMG_PENDING_VERIFY) {
    gOtaStabilizeUntilMs = millis() + 90000UL;
    gOtaValidationCompleted = false;
    Serial.println("[OTA] Novo firmware aguardando 90 segundos de estabilizacao...");
  }
#endif
  setLed(false);
}

// ============================================================================
// Background 24/7 Maintenance Tasks
// ============================================================================
void checkBootButtonFactoryReset() {
  if ((int)PIN_BOOT_BUTTON < 0) return;
  if (digitalRead(PIN_BOOT_BUTTON) == LOW) {
    if (gBootBtnPressStartMs == 0) {
      gBootBtnPressStartMs = millis();
    } else if (millis() - gBootBtnPressStartMs >= 5000UL) {
      Serial.println("[SYS] Botao BOOT pressionado por 5s -> Reset de Fabrica!");
      for (int i = 0; i < 8; i++) {
        setLed(i % 2 == 0);
        delay(80);
      }
      factoryResetSystem();
      ESP.restart();
    }
  } else {
    gBootBtnPressStartMs = 0;
  }
}

void maintainWifi24x7() {
  if (gApSetupMode) return;

  uint32_t now = millis();
  if (now - gLastWifiCheckMs < 15000UL) return;
  gLastWifiCheckMs = now;

  if (gStaticIpRecoveryRequired) {
    if (WiFi.status() != WL_CONNECTED) WiFi.reconnect();
    return;
  }

  if (WiFi.status() == WL_CONNECTED) {
    if (gWifiDisconnectedSinceMs != 0 || gRecoveryApStarted) {
      Serial.println("[WIFI] Reconectado ao roteador!");
      startHomeNetworkServices();
    }
  } else {
    if (gWifiDisconnectedSinceMs == 0) {
      gWifiDisconnectedSinceMs = now;
      Serial.println("[WIFI] Conexao perdida, tentando reconectar...");
    }
    WiFi.reconnect();

    // Open secured recovery AP only if enabled by user and offline > 2 minutes
    if (gConfig.recoveryApEnabled && !gRecoveryApStarted && (now - gWifiDisconnectedSinceMs > 120000UL)) {
      gRecoveryApStarted = true;
      WiFi.mode(WIFI_AP_STA);
      startSecuredSoftAp("AdBlock-ESP32-Recovery");
    }
  }
}

void checkScheduledBlocklistSync() {
  if (gApSetupMode || gConfig.autoUpdateMode == 0 || gHashEngine.sync.running) return;
  if (WiFi.status() != WL_CONNECTED) return;

  uint32_t nowMs = millis();
  if (nowMs - gLastAutoSyncCheckMs < 600000UL) return;
  gLastAutoSyncCheckMs = nowMs;

  time_t epoch = time(nullptr);
  if (epoch < 1700000000) return;

  uint32_t intervalSec = (gConfig.autoUpdateMode == 1) ? 86400UL : (7UL * 86400UL);
  if (gConfig.lastSyncEpoch == 0 || ((uint32_t)epoch - gConfig.lastSyncEpoch) >= intervalSec) {
    Serial.println("[SYNC] Atualizacao automatica agendada iniciada...");
    gHashEngine.startSyncAsync();
  }
}

void updateStatusLed() {
  uint32_t now = millis();
  if (gApSetupMode) {
    setLed(((now / 800UL) % 2) == 0);
    return;
  }
  if (gHashEngine.sync.running) {
    setLed(((now / 150UL) % 2) == 0);
    return;
  }
  if (gDnsServer.blockedPulseFlag) {
    gDnsServer.blockedPulseFlag = false;
    setLed(true);
    gLedOffAtMs = now + 35UL;
  }
  if (gLedOffAtMs > 0 && (int32_t)(now - gLedOffAtMs) >= 0) {
    setLed(false);
    gLedOffAtMs = 0;
  }
}

// ============================================================================
// Main Loop
// ============================================================================
void loop() {
  esp_task_wdt_reset();

  gDnsServer.handle();
  gWebServer.handleClient();

  if (gPendingFinishSetup && (int32_t)(millis() - gPendingFinishMs) >= 0) {
    gPendingFinishSetup = false;
    startHomeNetworkServices();
    if (gHashEngine.totalHashes == 0) {
      gHashEngine.startSyncAsync();
    }
  }
  if (gPendingReboot && (int32_t)(millis() - gPendingRebootMs) >= 0) {
    gPendingReboot = false;
    ESP.restart();
  }

#if defined(ADBLOCK_ESP32_ENABLE_OTA)
  if (!gOtaValidationCompleted && gOtaStabilizeUntilMs > 0 &&
      (int32_t)(millis() - gOtaStabilizeUntilMs) >= 0) {
    if (WiFi.status() == WL_CONNECTED && gDnsServer.running && !gApSetupMode) {
      esp_err_t result = esp_ota_mark_app_valid_cancel_rollback();
      gOtaValidationCompleted = true;
      gOtaStabilizeUntilMs = 0;
      Serial.printf("[OTA] Firmware validado apos estabilizacao: %d\n", (int)result);
    }
  }
#endif

  checkBootButtonFactoryReset();
  maintainWifi24x7();
  if (gAutoBootSyncAtMs > 0 && (int32_t)(millis() - gAutoBootSyncAtMs) >= 0) {
    gAutoBootSyncAtMs = 0;
    if (WiFi.status() == WL_CONNECTED) gHashEngine.requestBackgroundSync(false);
  }
  if (gHashEngine.resyncRequested && !gHashEngine.sync.running && !gApSetupMode && WiFi.status() == WL_CONNECTED) {
    gHashEngine.requestBackgroundSync(false);
  }
  checkScheduledBlocklistSync();
  gStats.periodicSave();
  updateStatusLed();

  delay(1);
}

#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <time.h>
#include <string.h>
#include <freertos/FreeRTOS.h>
#include <freertos/portmacro.h>

#if CONFIG_LWIP_IPV6
#include <esp_netif.h>
#include <lwip/opt.h>
#endif

class IPv6Diagnostics;
extern IPv6Diagnostics gIPv6Diagnostics;

// Volatile, bounded diagnostics only. No client identifiers or events are
// persisted to LittleFS.
class IPv6Diagnostics {
public:
  static constexpr uint8_t kMaxEvents = 12;
  static constexpr uint8_t kMaxRejects = 8;
  static constexpr uint8_t kMaxQueries = 12;

  enum EventType : uint8_t {
    EVENT_PREFIX_CHANGED = 1,
    EVENT_ADDRESS_APPEARED = 2,
    EVENT_ADDRESS_DISAPPEARED = 3,
    EVENT_ADDRESS_STATE_CHANGED = 4,
    EVENT_WIFI_CONNECTED = 5,
    EVENT_WIFI_DISCONNECTED = 6,
    EVENT_GOT_IP6_NOTIFICATION = 7
  };

  enum AddressState : uint8_t {
    ADDRESS_PREFERRED = 1,
    ADDRESS_PRESENT_NOT_PREFERRED = 2
  };

  struct AddressRecord {
    uint8_t ip[16] = {};
    uint8_t state = 0;
    bool used = false;
  };

  struct HistoryEvent {
    uint8_t type = 0;
    uint8_t ip[16] = {};
    uint32_t uptimeMs = 0;
    uint32_t epoch = 0;
  };

  struct RejectionRecord {
    uint8_t ip[16] = {};
    uint8_t result = 0;
    uint32_t uptimeMs = 0;
  };

  struct QueryRecord {
    uint8_t ip[16] = {};
    uint8_t result = 0;
    uint32_t uptimeMs = 0;
  };

  struct PendingEvent {
    uint8_t type = 0;
    uint8_t ip[16] = {};
  };

  void begin() {
    if (started) return;
    started = true;
  }

  // Called from the Arduino network-event task. It only copies fixed-size
  // records into a small queue; formatting, snapshots and panel work stay in loop().
  static void networkEvent(arduino_event_t *event) {
    if (!event) return;
    uint8_t type = 0;
    const uint8_t *ip = nullptr;
    switch (event->event_id) {
      case ARDUINO_EVENT_WIFI_STA_CONNECTED:
        type = EVENT_WIFI_CONNECTED;
        break;
      case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
        type = EVENT_WIFI_DISCONNECTED;
        break;
#if CONFIG_LWIP_IPV6
      case ARDUINO_EVENT_WIFI_STA_GOT_IP6:
        type = EVENT_GOT_IP6_NOTIFICATION;
        ip = reinterpret_cast<const uint8_t *>(event->event_info.got_ip6.ip6_info.ip.addr);
        break;
#endif
      default:
        return;
    }
    enqueuePending(type, ip);
  }

  void poll() {
    if (!started) begin();
    drainPending();
    const uint32_t now = millis();
    if ((uint32_t)(now - lastSampleMs) >= 5000UL) {
      lastSampleMs = now;
      sampleAddresses(!hasSample);
      hasSample = true;
    }
  }

  void recordDnsIPv6(const IPAddress &source, bool accepted, bool validationBypassed = false) {
    if (source.type() != IPv6) return;
    uint8_t sourceBytes[16];
    for (uint8_t i = 0; i < sizeof(sourceBytes); ++i) sourceBytes[i] = source[i];
    ++dnsQueries;
    dnsLastQueryMs = millis();
    memcpy(dnsLastSource, sourceBytes, sizeof(dnsLastSource));
    dnsLastAccepted = accepted;
    dnsLastBypassed = validationBypassed;
    dnsHasQuery = true;
    uint8_t result = validationBypassed ? kQueryBypassed
                       : accepted ? kQueryAccepted
                                  : classifyRejectedSource(source);
    QueryRecord &query = queries[queryHead];
    memcpy(query.ip, sourceBytes, sizeof(query.ip));
    query.result = result;
    query.uptimeMs = dnsLastQueryMs;
    queryHead = (uint8_t)((queryHead + 1) % kMaxQueries);
    if (queryCount < kMaxQueries) ++queryCount;
    if (accepted) {
      if (!validationBypassed) ++dnsAccepted;
      else ++dnsBypassed;
      return;
    }

    ++dnsRejected;
    RejectionRecord &record = rejects[rejectHead];
    memcpy(record.ip, sourceBytes, sizeof(record.ip));
    record.result = classifyRejectedSource(source);
    record.uptimeMs = dnsLastQueryMs;
    rejectHead = (uint8_t)((rejectHead + 1) % kMaxRejects);
    if (rejectCount < kMaxRejects) ++rejectCount;
  }

  void appendJson(String &out, bool wifiConnected, bool dnsServiceRunning,
                  bool dnsSocketBindOk) const {
    out += "\"ipv6Diagnostics\":{";
    out += "\"socketState\":\"";
    out += !dnsServiceRunning ? "not_started" : (dnsSocketBindOk ? "bind_ok" : "bind_failed");
    out += "\",\"queryState\":\"";
    out += dnsHasQuery ? "received" : "none_observed";
    out += "\",\"wifiConnected\":";
    out += wifiConnected ? "true" : "false";
    out += ",\"wifiConnectEvents\":" + String(wifiConnectEvents);
    out += ",\"wifiDisconnectEvents\":" + String(wifiDisconnectEvents);
    out += ",\"queueDrops\":" + String(queueDrops);
    out += ",\"currentPrefix\":\"";
    appendPrefix(out, currentPrefix, currentPrefixValid);
    out += "\",\"previousPrefix\":\"";
    appendPrefix(out, previousPrefix, previousPrefixValid);
    out += "\",\"lastChangeEpoch\":" + String(lastChangeEpoch);
    out += ",\"lastChangeUptimeMs\":" + String(lastChangeUptimeMs);
    out += ",\"queryAfterPrefixChange\":\"";
    out += !hasPrefixChange ? "no_prefix_change" : (dnsQueries > dnsQueriesAtLastPrefixChange ? "received" : "none_observed");
    out += "\"";
    out += ",\"addresses\":[";
    bool first = true;
    for (uint8_t i = 0; i < addressCount; ++i) {
      if (!addresses[i].used) continue;
      if (!first) out += ',';
      first = false;
      out += "{\"address\":\"";
      appendFullAddress(out, addresses[i].ip);
      out += "\",\"state\":\"";
      out += addresses[i].state == ADDRESS_PREFERRED ? "preferred" : "present_not_preferred";
      out += "\"}";
    }
    out += "],\"dnsIPv6Queries\":" + String(dnsQueries);
    out += ",\"dnsIPv6Accepted\":" + String(dnsAccepted);
    out += ",\"dnsIPv6Rejected\":" + String(dnsRejected);
    out += ",\"dnsIPv6Bypassed\":" + String(dnsBypassed);
    out += ",\"lastDnsQueryUptimeMs\":" + String(dnsHasQuery ? dnsLastQueryMs : 0);
    out += ",\"lastDnsValidation\":\"";
    out += !dnsHasQuery ? "none" : (dnsLastBypassed ? "bypassed" : (dnsLastAccepted ? "accepted" : "rejected"));
    out += "\",\"lastDnsSourceMasked\":\"";
    if (dnsHasQuery) appendMaskedSource(out, dnsLastSource);
    out += "\",\"recentChanges\":[";
    for (uint8_t n = 0; n < eventCount; ++n) {
      const uint8_t idx = (uint8_t)((eventHead + kMaxEvents - eventCount + n) % kMaxEvents);
      const HistoryEvent &event = events[idx];
      if (n) out += ',';
      out += "{\"type\":\"";
      out += eventName(event.type);
      out += "\",\"epoch\":" + String(event.epoch);
      out += ",\"uptimeMs\":" + String(event.uptimeMs);
      if (event.type == EVENT_PREFIX_CHANGED || event.type == EVENT_ADDRESS_APPEARED ||
          event.type == EVENT_ADDRESS_DISAPPEARED || event.type == EVENT_ADDRESS_STATE_CHANGED ||
          event.type == EVENT_GOT_IP6_NOTIFICATION) {
        out += ",\"address\":\"";
        appendFullAddress(out, event.ip);
        out += "\"";
      }
      out += '}';
    }
    out += "],\"recentRejects\":[";
    for (uint8_t n = 0; n < rejectCount; ++n) {
      const uint8_t idx = (uint8_t)((rejectHead + kMaxRejects - rejectCount + n) % kMaxRejects);
      if (n) out += ',';
      out += "{\"sourceMasked\":\"";
      appendMaskedSource(out, rejects[idx].ip);
      out += "\",\"result\":\"";
      out += rejectResultName(rejects[idx].result);
      out += "\",\"uptimeMs\":" + String(rejects[idx].uptimeMs) + '}';
    }
    out += "],\"recentQueries\":[";
    for (uint8_t n = 0; n < queryCount; ++n) {
      const uint8_t idx = (uint8_t)((queryHead + kMaxQueries - queryCount + n) % kMaxQueries);
      if (n) out += ',';
      out += "{\"sourceMasked\":\"";
      appendMaskedSource(out, queries[idx].ip);
      out += "\",\"result\":\"";
      out += queryResultName(queries[idx].result);
      out += "\",\"uptimeMs\":" + String(queries[idx].uptimeMs) + '}';
    }
    out += "]}";
  }

private:
  static constexpr uint8_t kPendingEvents = 8;
#if CONFIG_LWIP_IPV6
  static constexpr uint8_t kAddressSlots = LWIP_IPV6_NUM_ADDRESSES;
#else
  static constexpr uint8_t kAddressSlots = 1;
#endif
  static constexpr uint8_t kRejectNoGlobal = 1;
  static constexpr uint8_t kRejectDifferentPrefix = 2;
  static constexpr uint8_t kRejectOther = 3;
  static constexpr uint8_t kQueryAccepted = 0;
  static constexpr uint8_t kQueryBypassed = 4;

  bool started = false;
  bool currentPrefixValid = false;
  bool previousPrefixValid = false;
  bool lastKnownPrefixValid = false;
  bool hasPrefixChange = false;
  bool dnsHasQuery = false;
  bool dnsLastAccepted = false;
  bool dnsLastBypassed = false;
  bool hasSample = false;
  uint8_t currentPrefix[8] = {};
  uint8_t previousPrefix[8] = {};
  uint8_t lastKnownPrefix[8] = {};
  uint8_t dnsLastSource[16] = {};
  uint8_t addressCount = 0;
  uint8_t eventHead = 0;
  uint8_t eventCount = 0;
  uint8_t rejectHead = 0;
  uint8_t rejectCount = 0;
  uint8_t queryHead = 0;
  uint8_t queryCount = 0;
  uint8_t pendingHead = 0;
  uint8_t pendingTail = 0;
  uint32_t lastSampleMs = 0;
  uint32_t lastChangeUptimeMs = 0;
  uint32_t lastChangeEpoch = 0;
  uint32_t dnsQueriesAtLastPrefixChange = 0;
  uint32_t dnsLastQueryMs = 0;
  uint32_t dnsQueries = 0;
  uint32_t dnsAccepted = 0;
  uint32_t dnsRejected = 0;
  uint32_t dnsBypassed = 0;
  uint32_t wifiConnectEvents = 0;
  uint32_t wifiDisconnectEvents = 0;
  uint32_t queueDrops = 0;
  AddressRecord addresses[kAddressSlots];
  HistoryEvent events[kMaxEvents];
  RejectionRecord rejects[kMaxRejects];
  QueryRecord queries[kMaxQueries];
  PendingEvent pending[kPendingEvents];
  portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;

  static void enqueuePending(uint8_t type, const uint8_t *ip) {
    IPv6Diagnostics &self = instance();
    portENTER_CRITICAL(&self.mux);
    const uint8_t next = (uint8_t)((self.pendingHead + 1) % kPendingEvents);
    if (next == self.pendingTail) {
      ++self.queueDrops;
    } else {
      PendingEvent &event = self.pending[self.pendingHead];
      event.type = type;
      if (ip) memcpy(event.ip, ip, sizeof(event.ip));
      else memset(event.ip, 0, sizeof(event.ip));
      self.pendingHead = next;
    }
    portEXIT_CRITICAL(&self.mux);
  }

  static IPv6Diagnostics &instance() { return gIPv6Diagnostics; }

  static bool sameAddress(const uint8_t *a, const uint8_t *b) {
    return memcmp(a, b, 16) == 0;
  }

  static bool samePrefix(const uint8_t *a, const uint8_t *b) {
    return memcmp(a, b, 8) == 0;
  }

  static bool isGlobal(const esp_ip6_addr_t &ip) {
    esp_ip6_addr_t copy = ip;
    return esp_netif_ip6_get_addr_type(&copy) == ESP_IP6_ADDR_IS_GLOBAL;
  }

  static bool inList(const esp_ip6_addr_t *list, int count, const esp_ip6_addr_t &ip) {
    for (int i = 0; i < count; ++i) {
      if (memcmp(list[i].addr, ip.addr, sizeof(ip.addr)) == 0) return true;
    }
    return false;
  }

  void addEvent(uint8_t type, const uint8_t *ip = nullptr) {
    if (ip && (type == EVENT_ADDRESS_APPEARED || type == EVENT_ADDRESS_DISAPPEARED ||
               type == EVENT_ADDRESS_STATE_CHANGED) && eventCount > 0) {
      for (uint8_t n = 0; n < eventCount; ++n) {
        const uint8_t idx = (uint8_t)((eventHead + kMaxEvents - 1 - n) % kMaxEvents);
        const HistoryEvent &prior = events[idx];
        if (!sameAddress(prior.ip, ip)) continue;
        if (prior.type == type && (uint32_t)(millis() - prior.uptimeMs) < 6000UL) return;
        if (prior.type == EVENT_ADDRESS_APPEARED || prior.type == EVENT_ADDRESS_DISAPPEARED) break;
      }
    }
    HistoryEvent &event = events[eventHead];
    event.type = type;
    if (ip) memcpy(event.ip, ip, sizeof(event.ip));
    else memset(event.ip, 0, sizeof(event.ip));
    event.uptimeMs = millis();
    const time_t now = time(nullptr);
    event.epoch = now > 1700000000 ? (uint32_t)now : 0;
    eventHead = (uint8_t)((eventHead + 1) % kMaxEvents);
    if (eventCount < kMaxEvents) ++eventCount;
    if (type <= EVENT_ADDRESS_STATE_CHANGED) {
      lastChangeUptimeMs = event.uptimeMs;
      lastChangeEpoch = event.epoch;
    }
    if (type == EVENT_PREFIX_CHANGED) {
      hasPrefixChange = true;
      dnsQueriesAtLastPrefixChange = dnsQueries;
    }
  }

  void drainPending() {
    for (;;) {
      PendingEvent event;
      bool haveEvent = false;
      portENTER_CRITICAL(&mux);
      if (pendingTail != pendingHead) {
        event = pending[pendingTail];
        pendingTail = (uint8_t)((pendingTail + 1) % kPendingEvents);
        haveEvent = true;
      }
      portEXIT_CRITICAL(&mux);
      if (!haveEvent) break;
      if (event.type == EVENT_WIFI_CONNECTED) {
        ++wifiConnectEvents;
        addEvent(event.type);
        lastSampleMs = millis() - 5000UL;
      } else if (event.type == EVENT_WIFI_DISCONNECTED) {
        ++wifiDisconnectEvents;
        addEvent(event.type);
        lastSampleMs = millis() - 5000UL;
      } else if (event.type == EVENT_GOT_IP6_NOTIFICATION) {
#if CONFIG_LWIP_IPV6
        esp_ip6_addr_t ip6 = {};
        memcpy(ip6.addr, event.ip, sizeof(ip6.addr));
        if (isGlobal(ip6)) addEvent(EVENT_GOT_IP6_NOTIFICATION, event.ip);
#endif
        lastSampleMs = millis() - 5000UL;
      }
    }
  }

  void sampleAddresses(bool initial) {
#if CONFIG_LWIP_IPV6
    esp_netif_t *sta = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
    if (!sta) return;
    esp_ip6_addr_t all[LWIP_IPV6_NUM_ADDRESSES] = {};
    esp_ip6_addr_t preferred[LWIP_IPV6_NUM_ADDRESSES] = {};
    int allCount = esp_netif_get_all_ip6(sta, all);
    int preferredCount = esp_netif_get_all_preferred_ip6(sta, preferred);
    if (allCount < 0) allCount = 0;
    if (preferredCount < 0) preferredCount = 0;
    if (allCount > LWIP_IPV6_NUM_ADDRESSES) allCount = LWIP_IPV6_NUM_ADDRESSES;
    if (preferredCount > LWIP_IPV6_NUM_ADDRESSES) preferredCount = LWIP_IPV6_NUM_ADDRESSES;

    AddressRecord next[kAddressSlots] = {};
    uint8_t nextCount = 0;
    for (int i = 0; i < allCount && nextCount < kAddressSlots; ++i) {
      if (!isGlobal(all[i])) continue;
      AddressRecord &record = next[nextCount++];
      memcpy(record.ip, all[i].addr, sizeof(record.ip));
      record.state = inList(preferred, preferredCount, all[i])
                         ? ADDRESS_PREFERRED
                         : ADDRESS_PRESENT_NOT_PREFERRED;
      record.used = true;
    }

    int preferredGlobal = -1;
    for (uint8_t i = 0; i < nextCount; ++i) {
      if (next[i].state == ADDRESS_PREFERRED) {
        preferredGlobal = i;
        break;
      }
    }

    uint8_t newPrefix[8] = {};
    const bool newPrefixValid = preferredGlobal >= 0;
    if (newPrefixValid) memcpy(newPrefix, next[preferredGlobal].ip, sizeof(newPrefix));

    if (newPrefixValid && lastKnownPrefixValid && !samePrefix(lastKnownPrefix, newPrefix)) {
      memcpy(previousPrefix, lastKnownPrefix, sizeof(previousPrefix));
      previousPrefixValid = true;
      addEvent(EVENT_PREFIX_CHANGED, next[preferredGlobal].ip);
    }
    if (newPrefixValid) {
      memcpy(currentPrefix, newPrefix, sizeof(currentPrefix));
      memcpy(lastKnownPrefix, newPrefix, sizeof(lastKnownPrefix));
      currentPrefixValid = true;
      lastKnownPrefixValid = true;
    } else if (currentPrefixValid) {
      currentPrefixValid = false;
      memset(currentPrefix, 0, sizeof(currentPrefix));
    }

    for (uint8_t i = 0; i < addressCount; ++i) {
      bool found = false;
      for (uint8_t j = 0; j < nextCount; ++j) {
        if (sameAddress(addresses[i].ip, next[j].ip)) {
          found = true;
          if (addresses[i].state != next[j].state && !initial)
            addEvent(EVENT_ADDRESS_STATE_CHANGED, next[j].ip);
          break;
        }
      }
      if (!found && !initial) addEvent(EVENT_ADDRESS_DISAPPEARED, addresses[i].ip);
    }
    for (uint8_t i = 0; i < nextCount; ++i) {
      bool found = false;
      for (uint8_t j = 0; j < addressCount; ++j) {
        if (sameAddress(next[i].ip, addresses[j].ip)) { found = true; break; }
      }
      if (!found && !initial) addEvent(EVENT_ADDRESS_APPEARED, next[i].ip);
    }

    memcpy(addresses, next, sizeof(addresses));
    addressCount = nextCount;
#else
    (void)initial;
#endif
  }

  uint8_t classifyRejectedSource(const IPAddress &source) const {
    if (!currentPrefixValid) return kRejectNoGlobal;
    if (source[0] == 0xFE && (source[1] & 0xC0) == 0x80) return kRejectOther;
    if ((source[0] & 0xFE) == 0xFC) return kRejectOther;
    uint8_t sourcePrefix[8];
    for (uint8_t i = 0; i < sizeof(sourcePrefix); ++i) sourcePrefix[i] = source[i];
    return memcmp(sourcePrefix, currentPrefix, sizeof(sourcePrefix)) == 0
               ? kRejectOther
               : kRejectDifferentPrefix;
  }

  static const char *eventName(uint8_t type) {
    switch (type) {
      case EVENT_PREFIX_CHANGED: return "prefix_changed";
      case EVENT_ADDRESS_APPEARED: return "address_appeared";
      case EVENT_ADDRESS_DISAPPEARED: return "address_disappeared";
      case EVENT_ADDRESS_STATE_CHANGED: return "address_state_changed";
      case EVENT_WIFI_CONNECTED: return "wifi_connected";
      case EVENT_WIFI_DISCONNECTED: return "wifi_disconnected";
      case EVENT_GOT_IP6_NOTIFICATION: return "got_ip6_notification";
      default: return "unknown";
    }
  }

  static const char *rejectResultName(uint8_t result) {
    switch (result) {
      case kRejectNoGlobal: return "no_global_address";
      case kRejectDifferentPrefix: return "different_prefix";
      default: return "other_validation_rejection";
    }
  }

  static const char *queryResultName(uint8_t result) {
    if (result == kQueryAccepted) return "accepted";
    if (result == kQueryBypassed) return "bypassed";
    return rejectResultName(result);
  }

  static void appendFullAddress(String &out, const uint8_t *bytes) {
    char address[40];
    snprintf(address, sizeof(address),
             "%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x",
             (unsigned)bytes[0], (unsigned)bytes[1], (unsigned)bytes[2], (unsigned)bytes[3],
             (unsigned)bytes[4], (unsigned)bytes[5], (unsigned)bytes[6], (unsigned)bytes[7],
             (unsigned)bytes[8], (unsigned)bytes[9], (unsigned)bytes[10], (unsigned)bytes[11],
             (unsigned)bytes[12], (unsigned)bytes[13], (unsigned)bytes[14], (unsigned)bytes[15]);
    out += address;
  }

  static void appendPrefix(String &out, const uint8_t *bytes, bool valid) {
    if (!valid) return;
    char prefix[28];
    snprintf(prefix, sizeof(prefix), "%02x%02x:%02x%02x:%02x%02x:%02x%02x::/64",
             (unsigned)bytes[0], (unsigned)bytes[1], (unsigned)bytes[2], (unsigned)bytes[3],
             (unsigned)bytes[4], (unsigned)bytes[5], (unsigned)bytes[6], (unsigned)bytes[7]);
    out += prefix;
  }

  static void appendMaskedSource(String &out, const uint8_t *bytes) {
    char masked[40];
    snprintf(masked, sizeof(masked), "%02x%02x:%02x%02x:%02x%02x:%02x%02x:****:****:****:****",
             (unsigned)bytes[0], (unsigned)bytes[1], (unsigned)bytes[2], (unsigned)bytes[3],
             (unsigned)bytes[4], (unsigned)bytes[5], (unsigned)bytes[6], (unsigned)bytes[7]);
    out += masked;
  }
};


#pragma once

#include <cstdint>
#include <cstring>
#include <array>
#include <string>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>

enum IPAddressType : uint8_t { IPv4 = 4, IPv6 = 6 };

class IPAddress {
public:
  IPAddress() = default;
  bool fromString(const char *text) {
    if (!text) return false;
    uint8_t v4[4] = {};
    if (InetPtonA(AF_INET, text, v4) == 1) {
      type_ = IPv4; bytes_.fill(0); std::memcpy(bytes_.data(), v4, 4); return true;
    }
    uint8_t v6[16] = {};
    if (InetPtonA(AF_INET6, text, v6) == 1) {
      type_ = IPv6; std::memcpy(bytes_.data(), v6, 16); return true;
    }
    return false;
  }
  IPAddressType type() const { return type_; }
  uint8_t operator[](size_t index) const { return bytes_[index]; }
private:
  IPAddressType type_ = IPv4;
  std::array<uint8_t, 16> bytes_{};
};

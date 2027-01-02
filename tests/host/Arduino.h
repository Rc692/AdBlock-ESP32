#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <type_traits>

class String {
public:
  String() = default;
  String(const char *value) : value_(value ? value : "") {}
  template <typename T, typename = std::enable_if_t<std::is_integral<T>::value>>
  String(T value) : value_(std::to_string(value)) {}
  String &operator+=(const char *value) { value_ += value ? value : ""; return *this; }
  String &operator+=(char value) { value_ += value; return *this; }
  String &operator+=(const String &value) { value_ += value.value_; return *this; }
  const std::string &str() const { return value_; }
private:
  std::string value_;
};

inline String operator+(const char *left, const String &right) {
  String result(left); result += right; return result;
}
inline String operator+(const String &left, const char *right) {
  String result(left); result += right; return result;
}
inline String operator+(const String &left, const String &right) {
  String result(left); result += right; return result;
}

inline void safeStrCopy(char *out, const char *input, size_t capacity) {
  if (!out || capacity == 0) return;
  if (!input) input = "";
  size_t length = std::strlen(input);
  if (length >= capacity) length = capacity - 1;
  std::memcpy(out, input, length);
  out[length] = '\0';
}

inline void appendJsonEscaped(String &out, const char *input) {
  if (!input) return;
  for (const unsigned char *p = reinterpret_cast<const unsigned char *>(input); *p; ++p) {
    switch (*p) {
      case '"': out += "\\\""; break;
      case '\\': out += "\\\\"; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default: out += static_cast<char>(*p); break;
    }
  }
}

inline uint32_t millis() { return 1234; }

template <typename T> inline T min(T a, T b) { return a < b ? a : b; }

#pragma once

#include <stddef.h>
#include <stdint.h>

// Small, allocation-free helpers shared by persistent firmware records.
// Files are verified before the current copy is moved out of the way.
namespace FsPersistence {
static inline uint32_t hashByte(uint32_t hash, uint8_t value) {
  return (hash ^ value) * 16777619UL;
}

template <typename FileLike>
bool writeBytes(FileLike &file, const uint8_t *data, size_t size,
                uint32_t &hash, size_t &written) {
  size_t n = file.write(data, size);
  if (n != size) return false;
  for (size_t i = 0; i < size; ++i) hash = hashByte(hash, data[i]);
  written += n;
  return true;
}

template <typename FS>
bool verify(FS &fs, const char *path, size_t expectedSize, uint32_t expectedHash) {
  auto file = fs.open(path, "r");
  if (!file) return false;
  bool ok = file.size() == expectedSize;
  uint32_t hash = 2166136261UL;
  size_t readTotal = 0;
  uint8_t buffer[128];
  while (ok && readTotal < expectedSize) {
    size_t want = expectedSize - readTotal;
    if (want > sizeof(buffer)) want = sizeof(buffer);
    size_t got = file.read(buffer, want);
    if (got == 0) { ok = false; break; }
    for (size_t i = 0; i < got; ++i) hash = hashByte(hash, buffer[i]);
    readTotal += got;
  }
  file.close();
  return ok && readTotal == expectedSize && hash == expectedHash;
}

template <typename FS, typename Writer>
bool replace(FS &fs, const char *target, const char *temp, const char *backup,
             Writer writer) {
  if (fs.exists(temp) && !fs.remove(temp)) return false;
  auto file = fs.open(temp, "w");
  if (!file) return false;
  uint32_t hash = 2166136261UL;
  size_t expected = 0;
  bool ok = writer(file, hash, expected);
  file.flush();
  file.close();
  if (!ok || !verify(fs, temp, expected, hash)) return false;

  bool hadTarget = fs.exists(target);
  if (fs.exists(backup)) {
    // A leftover backup is only discarded while the current target is present.
    if (!hadTarget || !fs.remove(backup)) return false;
  }
  if (hadTarget && !fs.rename(target, backup)) return false;
  if (!fs.rename(temp, target)) {
    if (hadTarget && !fs.rename(backup, target)) return false;
    return false;
  }
  if (!verify(fs, target, expected, hash)) {
    fs.remove(target);
    if (hadTarget) fs.rename(backup, target);
    return false;
  }
  if (hadTarget) fs.remove(backup); // New target is already verified and authoritative.
  return true;
}

template <typename FS>
bool recover(FS &fs, const char *target, const char *temp, const char *backup,
             size_t expectedSize, uint32_t expectedHash) {
  if (fs.exists(target) && verify(fs, target, expectedSize, expectedHash)) {
    if (fs.exists(temp)) fs.remove(temp);
    if (fs.exists(backup)) fs.remove(backup);
    return true;
  }
  if (fs.exists(backup) && verify(fs, backup, expectedSize, expectedHash)) {
    if (fs.exists(target) && !fs.remove(target)) return false;
    if (!fs.rename(backup, target)) return false;
    return verify(fs, target, expectedSize, expectedHash);
  }
  if (!fs.exists(target) && fs.exists(temp) && verify(fs, temp, expectedSize, expectedHash)) {
    if (!fs.rename(temp, target)) return false;
    return verify(fs, target, expectedSize, expectedHash);
  }
  return false;
}

template <typename FS, typename Validator>
bool recoverWith(FS &fs, const char *target, const char *temp, const char *backup,
                 Validator valid) {
  if (fs.exists(target) && valid(target)) {
    if (fs.exists(temp)) fs.remove(temp);
    if (fs.exists(backup)) fs.remove(backup);
    return true;
  }
  if (fs.exists(backup) && valid(backup)) {
    if (fs.exists(target) && !fs.remove(target)) return false;
    if (!fs.rename(backup, target)) return false;
    return valid(target);
  }
  if (!fs.exists(target) && fs.exists(temp) && valid(temp)) {
    if (!fs.rename(temp, target)) return false;
    return valid(target);
  }
  return false;
}
} // namespace FsPersistence

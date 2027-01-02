#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

class HostLittleFS;

class File {
public:
  File() = default;
  File(HostLittleFS *fs, std::string path, bool writable);
  explicit operator bool() const { return open_; }
  size_t write(const uint8_t *data, size_t length);
  void flush() {}
  void close() { open_ = false; }
  size_t size() const;
  size_t read(uint8_t *out, size_t length);
  int read();
  int available() const;
private:
  HostLittleFS *fs_ = nullptr;
  std::string path_;
  bool writable_ = false;
  bool open_ = false;
  size_t cursor_ = 0;
};

class HostLittleFS {
public:
  std::map<std::string, std::vector<uint8_t>> files;
  bool failNextWriteOpen = false;
  bool failNextReadOpen = false;
  bool shortNextWrite = false;
  bool failNextRename = false;
  std::string failRenameFrom;
  std::string failRenameTo;
  bool failNextRemove = false;

  bool exists(const char *path) const { return files.find(path) != files.end(); }
  File open(const char *path, const char *mode);
  bool remove(const char *path) {
    if (failNextRemove) { failNextRemove = false; return false; }
    return files.erase(path) != 0;
  }
  bool rename(const char *from, const char *to) {
    if (failNextRename || (from == failRenameFrom && to == failRenameTo)) {
      failNextRename = false; failRenameFrom.clear(); failRenameTo.clear(); return false;
    }
    auto it = files.find(from);
    if (it == files.end() || files.find(to) != files.end()) return false;
    files[to] = std::move(it->second);
    files.erase(it);
    return true;
  }
  void clear() { files.clear(); failNextWriteOpen = failNextReadOpen = shortNextWrite = failNextRename = failNextRemove = false; failRenameFrom.clear(); failRenameTo.clear(); }
};

inline File::File(HostLittleFS *fs, std::string path, bool writable)
    : fs_(fs), path_(std::move(path)), writable_(writable), open_(true) {}
inline File HostLittleFS::open(const char *path, const char *mode) {
  const bool writeMode = mode && mode[0] == 'w';
  if (writeMode && failNextWriteOpen) { failNextWriteOpen = false; return {}; }
  if (!writeMode && failNextReadOpen) { failNextReadOpen = false; return {}; }
  if (writeMode) files[path].clear();
  else if (!exists(path)) return {};
  return File(this, path, writeMode);
}
inline size_t File::write(const uint8_t *data, size_t length) {
  if (!open_ || !writable_) return 0;
  size_t actual = length;
  if (fs_->shortNextWrite && length) { actual = length / 2; fs_->shortNextWrite = false; }
  auto &bytes = fs_->files[path_];
  bytes.insert(bytes.end(), data, data + actual);
  return actual;
}
inline size_t File::size() const {
  auto it = fs_->files.find(path_); return it == fs_->files.end() ? 0 : it->second.size();
}
inline size_t File::read(uint8_t *out, size_t length) {
  if (!open_ || writable_) return 0;
  auto it = fs_->files.find(path_); if (it == fs_->files.end() || cursor_ >= it->second.size()) return 0;
  size_t count = std::min(length, it->second.size() - cursor_);
  std::memcpy(out, it->second.data() + cursor_, count); cursor_ += count; return count;
}
inline int File::read() {
  uint8_t byte; return read(&byte, 1) == 1 ? byte : -1;
}
inline int File::available() const {
  auto it = fs_->files.find(path_); return it != fs_->files.end() && cursor_ < it->second.size();
}

inline HostLittleFS LittleFS;

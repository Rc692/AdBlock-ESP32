#pragma once

#include <Arduino.h>
#include <LittleFS.h>
#include <IPAddress.h>
#include <stdint.h>
#include <string.h>
#include "config.h"

static const uint8_t DNS_REWRITE_CAPACITY = 64;
static const size_t DNS_REWRITE_FILE_MAX = 32768;
static const size_t DNS_REWRITE_NAME_MAX = 127;

enum DnsRewriteType : uint8_t { DNS_REWRITE_A = 1, DNS_REWRITE_CNAME = 5, DNS_REWRITE_AAAA = 28 };
enum DnsRewriteMatch : uint8_t { DNS_REWRITE_EXACT = 0, DNS_REWRITE_WILDCARD = 1 };
enum DnsRewriteStoreState : uint8_t { DNS_REWRITE_UNAVAILABLE = 0, DNS_REWRITE_EMPTY, DNS_REWRITE_READY, DNS_REWRITE_INVALID };

struct DnsRewriteRecord {
  char domain[DNS_REWRITE_NAME_MAX + 1];
  char target[DNS_REWRITE_NAME_MAX + 1];
  uint8_t type;
  uint8_t match;
  bool enabled;
};

class DnsRewriteStore {
public:
  DnsRewriteStore()
      : state(DNS_REWRITE_UNAVAILABLE), lastWriteOk(true), records{}, staging{}, count(0), stagingCount(0) {
    safeStrCopy(lastError, "LittleFS indisponivel", sizeof(lastError));
  }

  DnsRewriteStoreState state;
  bool lastWriteOk;
  char lastError[96];

  bool begin() {
    count = 0;
    state = DNS_REWRITE_UNAVAILABLE;
    if (!gLittleFsReady) { setError("LittleFS indisponivel"); return false; }
    if (gFsMutex) xSemaphoreTake(gFsMutex, portMAX_DELAY);
    bool hasFile = LittleFS.exists("/rewrites.txt") || LittleFS.exists("/rewrites.tmp") || LittleFS.exists("/rewrites.bak");
    if (hasFile) {
      FsPersistence::recoverWith(LittleFS, "/rewrites.txt", "/rewrites.tmp", "/rewrites.bak",
        [&](const char *path) { return readFile(path, staging, stagingCount, false); });
    }
    if (!LittleFS.exists("/rewrites.txt")) {
      if (gFsMutex) xSemaphoreGive(gFsMutex);
      if (hasFile) { state = DNS_REWRITE_INVALID; setError("Arquivo de regras invalido e sem backup recuperavel"); return false; }
      state = DNS_REWRITE_EMPTY;
      setError("");
      return true;
    }
    stagingCount = 0;
    if (!readFile("/rewrites.txt", staging, stagingCount, false)) {
      if (gFsMutex) xSemaphoreGive(gFsMutex);
      state = DNS_REWRITE_INVALID;
      setError("Arquivo de regras invalido");
      return false;
    }
    memcpy(records, staging, sizeof(records));
    count = stagingCount;
    if (gFsMutex) xSemaphoreGive(gFsMutex);
    state = count ? DNS_REWRITE_READY : DNS_REWRITE_EMPTY;
    setError("");
    return true;
  }

  uint8_t size() const { return count; }

  const DnsRewriteRecord *at(uint8_t index) const { return index < count ? &records[index] : nullptr; }

  bool add(const char *domainRaw, const char *typeRaw, const char *targetRaw, bool wildcard, bool enabled) {
    DnsRewriteRecord candidate;
    if (!makeRecord(domainRaw, typeRaw, targetRaw, wildcard, enabled, candidate)) return fail("Regra ou destino invalido");
    if (!canWrite()) return false;
    if (count >= DNS_REWRITE_CAPACITY) return fail("Limite de 64 registros DNS atingido");
    if (findKey(records, count, candidate.domain, candidate.type, candidate.match) >= 0)
      return fail("Este registro ja existe; use editar");
    if (!validSetWith(candidate, -1)) return fail("CNAME conflitante, em ciclo ou acima da profundidade maxima");
    memcpy(staging, records, sizeof(records));
    staging[count] = candidate;
    stagingCount = count + 1;
    return commitStaging();
  }

  bool edit(const char *oldDomainRaw, const char *oldTypeRaw, bool oldWildcard,
            const char *domainRaw, const char *typeRaw, const char *targetRaw,
            bool wildcard, bool enabled) {
    DnsRewriteRecord oldKey, candidate;
    if (!makeKey(oldDomainRaw, oldTypeRaw, oldWildcard, oldKey) ||
        !makeRecord(domainRaw, typeRaw, targetRaw, wildcard, enabled, candidate)) return fail("Regra ou destino invalido");
    if (!canWrite()) return false;
    int index = findKey(records, count, oldKey.domain, oldKey.type, oldKey.match);
    if (index < 0) return fail("Regra original nao encontrada");
    int duplicate = findKey(records, count, candidate.domain, candidate.type, candidate.match);
    if (duplicate >= 0 && duplicate != index) return fail("Este registro ja existe");
    if (!validSetWith(candidate, index)) return fail("CNAME conflitante, em ciclo ou acima da profundidade maxima");
    stageWithout(index);
    staging[stagingCount++] = candidate;
    return commitStaging();
  }

  bool toggle(const char *domainRaw, const char *typeRaw, bool wildcard, bool enabled) {
    DnsRewriteRecord key;
    if (!makeKey(domainRaw, typeRaw, wildcard, key)) return fail("Chave da regra invalida");
    if (!canWrite()) return false;
    int index = findKey(records, count, key.domain, key.type, key.match);
    if (index < 0) return fail("Regra nao encontrada");
    if (enabled && records[index].type == DNS_REWRITE_CNAME) {
      DnsRewriteRecord candidate = records[index];
      candidate.enabled = true;
      if (!validSetWith(candidate, index)) return fail("CNAME em ciclo ou acima da profundidade maxima");
    }
    memcpy(staging, records, sizeof(records));
    stagingCount = count;
    staging[index].enabled = enabled;
    return commitStaging();
  }

  bool remove(const char *domainRaw, const char *typeRaw, bool wildcard) {
    DnsRewriteRecord key;
    if (!makeKey(domainRaw, typeRaw, wildcard, key)) return fail("Chave da regra invalida");
    if (!canWrite()) return false;
    int index = findKey(records, count, key.domain, key.type, key.match);
    if (index < 0) return fail("Regra nao encontrada");
    stageWithout(index);
    return commitStaging();
  }

  // Returns the most specific active rule set for a query name. Exact records
  // beat wildcards; wildcard rules match one or more labels at any depth.
  bool bestPattern(const char *query, char *patternOut, size_t outSize, uint8_t &matchOut) const {
    int best = -1;
    size_t bestSuffix = 0;
    bool bestExact = false;
    for (uint8_t i = 0; i < count; ++i) {
      const DnsRewriteRecord &r = records[i];
      if (!r.enabled) continue;
      bool exact = r.match == DNS_REWRITE_EXACT && strcmp(query, r.domain) == 0;
      size_t suffixLen = strlen(r.domain);
      bool wildcard = r.match == DNS_REWRITE_WILDCARD && wildcardMatches(query, r.domain, suffixLen);
      if (!exact && !wildcard) continue;
      if (exact && !bestExact) { best = i; bestExact = true; bestSuffix = suffixLen; }
      else if (exact && bestExact) { /* same pattern; keep first record */ }
      else if (!bestExact && suffixLen > bestSuffix) { best = i; bestSuffix = suffixLen; }
    }
    if (best < 0 || strlen(records[best].domain) + 1 > outSize) return false;
    safeStrCopy(patternOut, records[best].domain, outSize);
    matchOut = records[best].match;
    return true;
  }

  const DnsRewriteRecord *recordFor(const char *pattern, uint8_t match, uint8_t type) const {
    for (uint8_t i = 0; i < count; ++i) {
      const DnsRewriteRecord &r = records[i];
      if (r.enabled && r.match == match && r.type == type && strcmp(r.domain, pattern) == 0) return &r;
    }
    return nullptr;
  }

  void appendJson(String &out) const {
    out += "{\"ok\":true,\"ready\":";
    out += (state == DNS_REWRITE_EMPTY || state == DNS_REWRITE_READY) ? "true" : "false";
    out += ",\"persistence\":\"";
    out += state == DNS_REWRITE_UNAVAILABLE ? "unavailable" :
           state == DNS_REWRITE_INVALID || !lastWriteOk ? "error" : "ok";
    out += "\",\"used\":" + String(count) + ",\"capacity\":" + String(DNS_REWRITE_CAPACITY) + ",\"lastError\":\"";
    appendJsonEscaped(out, lastError);
    out += "\",\"rules\":[";
    for (uint8_t i = 0; i < count; ++i) {
      if (i) out += ',';
      const DnsRewriteRecord &r = records[i];
      out += "{\"domain\":\""; appendJsonEscaped(out, r.domain); out += "\",\"match\":\"";
      out += r.match == DNS_REWRITE_WILDCARD ? "wildcard" : "exact";
      out += "\",\"type\":\""; out += typeName(r.type); out += "\",\"target\":\"";
      appendJsonEscaped(out, r.target);
      out += "\",\"enabled\":"; out += r.enabled ? "true" : "false"; out += '}';
    }
    out += "]}";
  }

  static const char *typeName(uint8_t type) {
    if (type == DNS_REWRITE_A) return "A";
    if (type == DNS_REWRITE_AAAA) return "AAAA";
    if (type == DNS_REWRITE_CNAME) return "CNAME";
    return "?";
  }

  static bool parseType(const char *raw, uint8_t &type) {
    if (!raw) return false;
    if (!strcmp(raw, "A")) type = DNS_REWRITE_A;
    else if (!strcmp(raw, "AAAA")) type = DNS_REWRITE_AAAA;
    else if (!strcmp(raw, "CNAME")) type = DNS_REWRITE_CNAME;
    else return false;
    return true;
  }

  static bool normalizeDomain(const char *raw, char *out, size_t outSize, bool allowWildcard) {
    if (!raw) return false;
    while (*raw == ' ' || *raw == '\t') ++raw;
    size_t len = strlen(raw);
    while (len && (raw[len - 1] == ' ' || raw[len - 1] == '\t')) --len;
    bool wildcard = len >= 2 && raw[0] == '*' && raw[1] == '.';
    if (wildcard) {
      if (!allowWildcard) return false;
      raw += 2; len -= 2;
    }
    if (len && raw[len - 1] == '.') --len;
    if (!len || len > DNS_REWRITE_NAME_MAX || len + 1 > outSize) return false;
    size_t labelStart = 0;
    for (size_t i = 0; i <= len; ++i) {
      if (i == len || raw[i] == '.') {
        size_t labelLen = i - labelStart;
        if (!labelLen || labelLen > 63 || raw[labelStart] == '-' || raw[i - 1] == '-') return false;
        labelStart = i + 1;
        continue;
      }
      char c = raw[i];
      if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '-')) return false;
    }
    for (size_t i = 0; i < len; ++i) {
      char c = raw[i]; out[i] = (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c;
    }
    out[len] = '\0';
    return true;
  }

private:
  DnsRewriteRecord records[DNS_REWRITE_CAPACITY];
  DnsRewriteRecord staging[DNS_REWRITE_CAPACITY];
  uint8_t count;
  uint8_t stagingCount;

  void setError(const char *message) { safeStrCopy(lastError, message ? message : "", sizeof(lastError)); }
  bool fail(const char *message) { setError(message); return false; }
  bool canWrite() {
    if (!gLittleFsReady) return fail("LittleFS indisponivel");
    if (state == DNS_REWRITE_INVALID || state == DNS_REWRITE_UNAVAILABLE) return fail("Persistencia das regras indisponivel");
    return true;
  }

  static bool wildcardMatches(const char *query, const char *suffix, size_t suffixLen) {
    size_t queryLen = strlen(query);
    return queryLen > suffixLen + 1 && query[queryLen - suffixLen - 1] == '.' &&
           strcmp(query + queryLen - suffixLen, suffix) == 0;
  }

  static int findKey(const DnsRewriteRecord *list, uint8_t n, const char *domain, uint8_t type, uint8_t match) {
    for (uint8_t i = 0; i < n; ++i)
      if (list[i].type == type && list[i].match == match && strcmp(list[i].domain, domain) == 0) return i;
    return -1;
  }

  static bool makeKey(const char *domainRaw, const char *typeRaw, bool wildcard, DnsRewriteRecord &out) {
    memset(&out, 0, sizeof(out));
    if (!parseType(typeRaw, out.type) || !normalizeDomain(domainRaw, out.domain, sizeof(out.domain), wildcard)) return false;
    out.match = wildcard ? DNS_REWRITE_WILDCARD : DNS_REWRITE_EXACT;
    return true;
  }

  static bool makeRecord(const char *domainRaw, const char *typeRaw, const char *targetRaw,
                         bool wildcard, bool enabled, DnsRewriteRecord &out) {
    if (!makeKey(domainRaw, typeRaw, wildcard, out) || !targetRaw) return false;
    if (out.type == DNS_REWRITE_CNAME) {
      if (!normalizeDomain(targetRaw, out.target, sizeof(out.target), false)) return false;
    } else {
      IPAddress ip;
      if (!ip.fromString(targetRaw)) return false;
      if (out.type == DNS_REWRITE_A && ip.type() != IPv4) return false;
      if (out.type == DNS_REWRITE_AAAA && ip.type() != IPv6) return false;
      safeStrCopy(out.target, targetRaw, sizeof(out.target));
      for (size_t i = 0; out.target[i]; ++i) if (out.target[i] >= 'A' && out.target[i] <= 'Z') out.target[i] += 32;
    }
    out.enabled = enabled;
    return true;
  }

  static bool keyConflicts(const DnsRewriteRecord &a, const DnsRewriteRecord &b) {
    return a.match == b.match && strcmp(a.domain, b.domain) == 0 &&
           (a.type == DNS_REWRITE_CNAME || b.type == DNS_REWRITE_CNAME);
  }

  bool validSetWith(const DnsRewriteRecord &candidate, int replacedIndex) const {
    for (uint8_t i = 0; i < count; ++i) {
      if (i == replacedIndex) continue;
      if (keyConflicts(candidate, records[i])) return false;
    }
    if (candidate.type != DNS_REWRITE_CNAME || !candidate.enabled) return true;
    char current[DNS_REWRITE_NAME_MAX + 1];
    safeStrCopy(current, candidate.target, sizeof(current));
    char seen[9][DNS_REWRITE_NAME_MAX + 1] = {};
    uint8_t depth = 0;
    uint8_t edges = 1; // The candidate CNAME itself is the first link.
    while (depth < 8) {
      for (uint8_t i = 0; i < depth; ++i) if (!strcmp(seen[i], current)) return false;
      safeStrCopy(seen[depth++], current, sizeof(seen[0]));
      if (candidateMatches(current, candidate)) return false;
      const DnsRewriteRecord *next = findCname(current, replacedIndex);
      if (!next) return true;
      if (edges >= 8) return false;
      ++edges;
      safeStrCopy(current, next->target, sizeof(current));
    }
    return findCname(current, replacedIndex) == nullptr;
  }

  static bool candidateMatches(const char *name, const DnsRewriteRecord &candidate) {
    return candidate.match == DNS_REWRITE_EXACT ? !strcmp(name, candidate.domain) :
      wildcardMatches(name, candidate.domain, strlen(candidate.domain));
  }

  const DnsRewriteRecord *findCname(const char *name, int replacedIndex) const {
    const DnsRewriteRecord *best = nullptr;
    size_t bestLen = 0;
    for (uint8_t i = 0; i < count; ++i) {
      const DnsRewriteRecord &r = records[i];
      if ((int)i == replacedIndex || !r.enabled || r.type != DNS_REWRITE_CNAME) continue;
      bool exact = r.match == DNS_REWRITE_EXACT && !strcmp(name, r.domain);
      size_t n = strlen(r.domain);
      bool wild = r.match == DNS_REWRITE_WILDCARD && wildcardMatches(name, r.domain, n);
      if (exact) return &r;
      if (wild && n > bestLen) { best = &r; bestLen = n; }
    }
    return best;
  }

  void stageWithout(uint8_t omitted) {
    stagingCount = 0;
    for (uint8_t i = 0; i < count; ++i) if (i != omitted) staging[stagingCount++] = records[i];
  }

  bool commitStaging() {
    if (gFsMutex) xSemaphoreTake(gFsMutex, portMAX_DELAY);
    bool ok = FsPersistence::replace(LittleFS, "/rewrites.txt", "/rewrites.tmp", "/rewrites.bak",
      [&](File &file, uint32_t &hash, size_t &size) {
        static const uint8_t header[] = { 'D','R','1','\n' };
        if (!FsPersistence::writeBytes(file, header, sizeof(header), hash, size)) return false;
        for (uint8_t i = 0; i < stagingCount; ++i) {
          const DnsRewriteRecord &r = staging[i];
          char line[290];
          int n = snprintf(line, sizeof(line), "%u|%u|%s|%s|%s\n", r.enabled ? 1U : 0U,
                           (unsigned)r.match, r.domain, typeName(r.type), r.target);
          if (n <= 0 || (size_t)n >= sizeof(line) || size + (size_t)n > DNS_REWRITE_FILE_MAX ||
              !FsPersistence::writeBytes(file, (const uint8_t *)line, (size_t)n, hash, size)) return false;
        }
        return size <= DNS_REWRITE_FILE_MAX;
      });
    if (gFsMutex) xSemaphoreGive(gFsMutex);
    if (!ok) { lastWriteOk = false; setError("Falha ao validar ou substituir /rewrites.txt"); return false; }
    memcpy(records, staging, sizeof(records));
    count = stagingCount;
    state = count ? DNS_REWRITE_READY : DNS_REWRITE_EMPTY;
    lastWriteOk = true;
    setError("");
    return true;
  }

  static bool splitLine(char *line, char *fields[5]) {
    fields[0] = line;
    uint8_t n = 1;
    for (char *p = line; *p; ++p) if (*p == '|') {
      *p = '\0';
      if (n >= 5) return false;
      fields[n++] = p + 1;
    }
    return n == 5;
  }

  static bool parseLine(char *line, DnsRewriteRecord &out) {
    char *fields[5];
    if (!splitLine(line, fields)) return false;
    if ((strcmp(fields[0], "0") && strcmp(fields[0], "1")) ||
        (strcmp(fields[1], "0") && strcmp(fields[1], "1"))) return false;
    bool wildcard = !strcmp(fields[1], "1");
    if (!makeRecord(fields[2], fields[3], fields[4], wildcard, !strcmp(fields[0], "1"), out)) return false;
    return true;
  }

  bool readFile(const char *path, DnsRewriteRecord *out, uint8_t &outCount, bool install) {
    outCount = 0;
    File file = LittleFS.open(path, "r");
    if (!file) return false;
    if (file.size() < 4 || file.size() > DNS_REWRITE_FILE_MAX) { file.close(); return false; }
    const uint8_t header[] = { 'D','R','1','\n' };
    uint8_t gotHeader[4];
    if (file.read(gotHeader, sizeof(gotHeader)) != sizeof(gotHeader) || memcmp(header, gotHeader, sizeof(header))) {
      file.close(); return false;
    }
    char line[290];
    size_t used = 0;
    bool ok = true;
    while (file.available()) {
      int c = file.read();
      if (c < 0) { ok = false; break; }
      if (c == '\n') {
        if (used == 0 || used >= sizeof(line)) { ok = false; break; }
        line[used] = '\0';
        DnsRewriteRecord parsed;
        if (!parseLine(line, parsed) || outCount >= DNS_REWRITE_CAPACITY) { ok = false; break; }
        for (uint8_t i = 0; i < outCount; ++i) {
          if (keyConflicts(parsed, out[i]) ||
              (parsed.match == out[i].match && parsed.type == out[i].type && !strcmp(parsed.domain, out[i].domain))) {
            ok = false; break;
          }
        }
        if (!ok) break;
        out[outCount++] = parsed;
        used = 0;
      } else {
        if (used + 1 >= sizeof(line) || c == '\r') { ok = false; break; }
        line[used++] = (char)c;
      }
    }
    if (used != 0) ok = false;
    file.close();
    if (!ok) return false;
    // Validate CNAME cycles against the complete staged table.
    if (!install) {
      DnsRewriteRecord *previous = staging;
      uint8_t previousCount = stagingCount;
      memcpy(staging, out, sizeof(records)); stagingCount = outCount;
      for (uint8_t i = 0; i < stagingCount; ++i) {
        if (staging[i].type == DNS_REWRITE_CNAME && staging[i].enabled && !validStagedCname(i)) {
          memcpy(staging, previous, sizeof(records)); stagingCount = previousCount; return false;
        }
      }
      memcpy(staging, previous, sizeof(records)); stagingCount = previousCount;
    }
    return true;
  }

  bool validStagedCname(uint8_t start) const {
    char current[DNS_REWRITE_NAME_MAX + 1];
    safeStrCopy(current, staging[start].target, sizeof(current));
    char seen[9][DNS_REWRITE_NAME_MAX + 1] = {};
    uint8_t depth = 0;
    uint8_t edges = 1;
    while (depth < 8) {
      for (uint8_t j = 0; j < depth; ++j) if (!strcmp(seen[j], current)) return false;
      safeStrCopy(seen[depth++], current, sizeof(seen[0]));
      const DnsRewriteRecord *next = bestCnameStaged(current);
      if (!next) return true;
      if (edges >= 8) return false;
      ++edges;
      safeStrCopy(current, next->target, sizeof(current));
    }
    return bestCnameStaged(current) == nullptr;
  }

  const DnsRewriteRecord *bestCnameStaged(const char *name) const {
    const DnsRewriteRecord *best = nullptr;
    size_t bestLen = 0;
    for (uint8_t i = 0; i < stagingCount; ++i) {
      const DnsRewriteRecord &r = staging[i];
      if (!r.enabled || r.type != DNS_REWRITE_CNAME) continue;
      if (r.match == DNS_REWRITE_EXACT && !strcmp(name, r.domain)) return &r;
      size_t n = strlen(r.domain);
      if (r.match == DNS_REWRITE_WILDCARD && wildcardMatches(name, r.domain, n) && n > bestLen) {
        best = &r; bestLen = n;
      }
    }
    return best;
  }
};

extern DnsRewriteStore gDnsRewrites;

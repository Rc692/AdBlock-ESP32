#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>

#include "dns_rewrites_host.h"

bool gLittleFsReady = true;
void *gFsMutex = nullptr;
DnsRewriteStore gDnsRewrites;

static const uint16_t DNS_MAX_PACKET = 512;
static const uint16_t DOH_MAX_PKT = 320;
enum QueryStatus : uint8_t { QS_ALLOWED = 0 };
struct HostConfig { uint8_t upstreamMode = 1; char dohUrl1[128] = {}; } gConfig;
bool dohPausedForSync = false;
struct HostStats {
  int count = 0;
  void recordQuery(const char *, const IPAddress &, uint16_t, uint8_t, uint16_t) { ++count; }
} gStats;

class HostUdp {
public:
  std::vector<uint8_t> pending;
  std::vector<uint8_t> lastPacket;
  void beginPacket(const IPAddress &, uint16_t) { pending.clear(); }
  size_t write(const uint8_t *data, size_t size) { pending.insert(pending.end(), data, data + size); return size; }
  int endPacket() { lastPacket = pending; return 1; }
};

class HostDnsHarness {
public:
  uint8_t pktBuf[DNS_MAX_PACKET] = {};
  uint8_t cache[4][16] = {};
  HostUdp clientUdp;
  bool forwarded = false;
  uint16_t forwardedQtype = 0;
  std::string forwardedDomain;
  std::vector<uint8_t> upstreamQuery;
  std::vector<uint8_t> rewritePrefix;

#include "dns_server_methods.inc"

  bool enqueueDohJob(const IPAddress &, uint16_t, uint16_t, uint16_t, bool, uint32_t,
                     const char *, const uint8_t *, int, const char *, const uint8_t *, uint16_t) { return false; }
  void forwardQueryViaUdp(const IPAddress &, uint16_t, uint16_t, uint16_t qtype, bool, uint32_t,
                          const char *domain, const uint8_t *query, int length, const char *,
                          const uint8_t *prefix, uint16_t prefixLength) {
    forwarded = true; forwardedQtype = qtype; forwardedDomain = domain;
    upstreamQuery.assign(query, query + length);
    if (prefix && prefixLength) rewritePrefix.assign(prefix, prefix + prefixLength);
  }
};

static int passed = 0;
static int failed = 0;
static void check(bool condition, const char *name) {
  if (condition) { ++passed; std::printf("PASS %s\n", name); }
  else { ++failed; std::printf("FAIL %s\n", name); }
}

static void resetFs() { LittleFS.clear(); gLittleFsReady = true; }

static bool hasPattern(const DnsRewriteStore &store, const char *name, const char *expected, uint8_t expectedMatch) {
  char out[DNS_REWRITE_NAME_MAX + 1] = {};
  uint8_t match = 255;
  return store.bestPattern(name, out, sizeof(out), match) && std::strcmp(out, expected) == 0 && match == expectedMatch;
}

static void testValidationAndLookup() {
  resetFs(); DnsRewriteStore store; check(store.begin(), "new store begins without formatting");
  check(store.add("server.test", "A", "192.0.2.10", false, true), "add A persists");
  check(store.add("server.test", "AAAA", "2001:db8::10", false, true), "add AAAA persists independently");
  check(!store.add("bad_name.test", "A", "192.0.2.11", false, true), "reject invalid domain");
  check(!store.add("bad.test", "A", "999.1.1.1", false, true), "reject invalid IPv4");
  check(!store.add("bad.test", "AAAA", "not-ipv6", false, true), "reject invalid IPv6");
  check(!store.add("bad.test", "MX", "192.0.2.1", false, true), "reject unsupported record type");
  check(store.recordFor("server.test", DNS_REWRITE_EXACT, DNS_REWRITE_A) != nullptr, "A record lookup");
  check(store.recordFor("server.test", DNS_REWRITE_EXACT, DNS_REWRITE_AAAA) != nullptr, "AAAA record lookup");

  check(store.add("wild.test", "A", "192.0.2.20", true, true), "add wildcard");
  check(store.add("deep.wild.test", "A", "192.0.2.30", true, true), "add more-specific wildcard");
  check(store.add("one.deep.wild.test", "A", "192.0.2.40", false, true), "add exact over wildcard");
  check(hasPattern(store, "a.wild.test", "wild.test", DNS_REWRITE_WILDCARD), "wildcard one level");
  check(hasPattern(store, "a.b.wild.test", "wild.test", DNS_REWRITE_WILDCARD), "wildcard recursive multi-level");
  check(hasPattern(store, "x.deep.wild.test", "deep.wild.test", DNS_REWRITE_WILDCARD), "longest wildcard wins");
  check(hasPattern(store, "one.deep.wild.test", "one.deep.wild.test", DNS_REWRITE_EXACT), "exact wins wildcard");
  char root[128] = {};
  uint8_t match = 0;
  check(!store.bestPattern("wild.test", root, sizeof(root), match), "wildcard does not match apex");

  check(store.toggle("wild.test", "A", true, false), "disable rule persists");
  check(!store.bestPattern("a.wild.test", root, sizeof(root), match), "disabled rule is not selected");
  check(store.toggle("wild.test", "A", true, true), "reactivate rule persists");
  check(store.edit("server.test", "A", false, "server.test", "A", "192.0.2.99", false, true), "edit rule persists");
  check(std::strcmp(store.recordFor("server.test", DNS_REWRITE_EXACT, DNS_REWRITE_A)->target, "192.0.2.99") == 0, "edited value is active");
  check(store.remove("server.test", "AAAA", false), "delete rule persists");
  check(store.recordFor("server.test", DNS_REWRITE_EXACT, DNS_REWRITE_AAAA) == nullptr, "deleted rule absent");
}

static void testCnameValidationAndCapacity() {
  resetFs(); DnsRewriteStore store; store.begin();
  check(store.add("alias.test", "CNAME", "target.test", false, true), "add CNAME");
  check(store.add("target.test", "CNAME", "final.test", false, true), "add chained CNAME");
  check(store.add("final.test", "A", "192.0.2.44", false, true), "add local CNAME target address");
  check(!store.add("final.test", "CNAME", "alias.test", false, true), "CNAME is exclusive with A/AAAA at same name");
  check(store.add("cycle-a.test", "CNAME", "cycle-b.test", false, true), "first cycle edge accepted");
  check(!store.add("cycle-b.test", "CNAME", "cycle-a.test", false, true), "reject CNAME cycle");

  resetFs(); DnsRewriteStore depth; depth.begin();
  check(depth.add("d8.test", "CNAME", "external.test", false, true), "CNAME depth edge 1");
  for (int i = 7; i >= 1; --i) {
    char from[24], to[24]; std::snprintf(from, sizeof(from), "d%d.test", i); std::snprintf(to, sizeof(to), "d%d.test", i + 1);
    if (!depth.add(from, "CNAME", to, false, true)) { check(false, "CNAME chain through maximum depth"); return; }
  }
  check(depth.size() == 8, "eight-link CNAME chain accepted");
  check(!depth.add("d0.test", "CNAME", "d1.test", false, true), "reject CNAME chain deeper than eight");

  resetFs(); DnsRewriteStore capacity; capacity.begin();
  bool allAdded = true;
  for (int i = 0; i < DNS_REWRITE_CAPACITY; ++i) {
    char name[32], ip[32]; std::snprintf(name, sizeof(name), "n%d.test", i); std::snprintf(ip, sizeof(ip), "192.0.2.%d", i + 1);
    allAdded = allAdded && capacity.add(name, "A", ip, false, true);
  }
  check(allAdded && capacity.size() == 64, "64 individual DNS records accepted");
  check(!capacity.add("overflow.test", "A", "192.0.2.200", false, true), "65th DNS record rejected");
}

static void testPersistence() {
  resetFs(); DnsRewriteStore first; first.begin();
  check(first.add("persist.test", "A", "192.0.2.70", false, true), "persist initial record");
  const std::vector<uint8_t> oldBytes = LittleFS.files["/rewrites.txt"];
  DnsRewriteStore restarted; check(restarted.begin(), "reinitialize store from disk");
  check(restarted.size() == 1 && restarted.recordFor("persist.test", DNS_REWRITE_EXACT, DNS_REWRITE_A), "reload persisted record");

  LittleFS.failNextWriteOpen = true;
  check(!restarted.add("open-fail.test", "A", "192.0.2.71", false, true), "write-open failure is reported");
  check(restarted.size() == 1 && !restarted.recordFor("open-fail.test", DNS_REWRITE_EXACT, DNS_REWRITE_A),
        "write-open failure preserves active table");

  LittleFS.shortNextWrite = true;
  check(!restarted.add("partial.test", "A", "192.0.2.71", false, true), "short write reports failure");
  check(restarted.size() == 1, "failed write leaves active table unchanged");
  check(LittleFS.files["/rewrites.txt"] == oldBytes, "failed write preserves prior file bytes");

  LittleFS.failRenameFrom = "/rewrites.tmp"; LittleFS.failRenameTo = "/rewrites.txt";
  check(!restarted.add("rename.test", "A", "192.0.2.72", false, true), "rename failure reports failure");
  check(restarted.size() == 1 && LittleFS.files["/rewrites.txt"] == oldBytes, "rename failure restores previous file and table");

  resetFs(); LittleFS.files["/rewrites.txt"] = {'x','x','x'};
  DnsRewriteStore invalid; check(!invalid.begin() && invalid.state == DNS_REWRITE_INVALID, "invalid file disables store");
  check(LittleFS.files.find("/rewrites.txt") != LittleFS.files.end(), "invalid file is not formatted or erased");

  resetFs(); DnsRewriteStore source; source.begin(); source.add("backup.test", "A", "192.0.2.73", false, true);
  LittleFS.files["/rewrites.bak"] = LittleFS.files["/rewrites.txt"];
  LittleFS.files["/rewrites.txt"] = {'b','a','d'};
  DnsRewriteStore recovered; check(recovered.begin(), "recover valid backup");
  check(recovered.recordFor("backup.test", DNS_REWRITE_EXACT, DNS_REWRITE_A) != nullptr, "recovered backup content loaded");
  check(LittleFS.files.find("/rewrites.bak") == LittleFS.files.end(), "recovered backup promoted to target");
}

static int makeQuery(HostDnsHarness &wire, const char *domain, uint16_t type, uint16_t qclass = 1,
                     uint8_t flags2 = 0x01, uint8_t flags3 = 0x00, uint16_t qdCount = 1) {
  std::memset(wire.pktBuf, 0, sizeof(wire.pktBuf));
  wire.pktBuf[0] = 0x3a; wire.pktBuf[1] = 0x7c;
  wire.pktBuf[2] = flags2; wire.pktBuf[3] = flags3;
  wire.pktBuf[4] = static_cast<uint8_t>(qdCount >> 8); wire.pktBuf[5] = static_cast<uint8_t>(qdCount);
  size_t pos = 12;
  if (!HostDnsHarness::appendWireName(wire.pktBuf, sizeof(wire.pktBuf), pos, domain)) return -1;
  wire.pktBuf[pos++] = static_cast<uint8_t>(type >> 8); wire.pktBuf[pos++] = static_cast<uint8_t>(type);
  wire.pktBuf[pos++] = static_cast<uint8_t>(qclass >> 8); wire.pktBuf[pos++] = static_cast<uint8_t>(qclass);
  return static_cast<int>(pos);
}

static bool answerAt(const std::vector<uint8_t> &packet, size_t &pos, uint16_t expectedType,
                     std::string &owner, std::vector<uint8_t> &rdata) {
  size_t end = 0;
  char decoded[DNS_REWRITE_NAME_MAX + 1] = {};
  if (!HostDnsHarness::decodeWireName(packet.data(), packet.size(), pos, decoded, sizeof(decoded), end) || end + 10 > packet.size()) return false;
  uint16_t type = static_cast<uint16_t>((packet[end] << 8) | packet[end + 1]);
  uint16_t klass = static_cast<uint16_t>((packet[end + 2] << 8) | packet[end + 3]);
  uint16_t length = static_cast<uint16_t>((packet[end + 8] << 8) | packet[end + 9]);
  if (type != expectedType || klass != 1 || end + 10 + length > packet.size()) return false;
  owner = decoded;
  rdata.assign(packet.begin() + static_cast<std::ptrdiff_t>(end + 10),
               packet.begin() + static_cast<std::ptrdiff_t>(end + 10 + length));
  pos = end + 10 + length;
  return true;
}

static void testRealDnsWirePath() {
  resetFs(); check(gDnsRewrites.begin(), "real DNS store starts empty");
  HostDnsHarness wire; IPAddress client; client.fromString("192.0.2.200");

  check(gDnsRewrites.add("host.test", "A", "192.0.2.80", false, true), "wire fixture A");
  int qEnd = makeQuery(wire, "host.test", DNS_REWRITE_A, 1, 0x01, 0x10);
  check(qEnd > 0 && wire.tryHandleDnsRewrite(client, 53000, 0x3a7c, "host.test", 1, 1, qEnd,
                                             qEnd, false, 1000), "real resolver handles A query");
  const auto &aReply = wire.clientUdp.lastPacket;
  check(aReply.size() >= 12 && aReply[0] == 0x3a && aReply[1] == 0x7c, "A reply preserves transaction ID");
  check(aReply[2] == 0x81 && aReply[3] == 0x90, "A reply QR/RD/RA/CD flags");
  check(aReply[4] == 0 && aReply[5] == 1 && aReply[6] == 0 && aReply[7] == 1, "A reply question and answer counts");
  size_t answerPos = static_cast<size_t>(qEnd); std::string owner; std::vector<uint8_t> rdata;
  check(answerAt(aReply, answerPos, DNS_REWRITE_A, owner, rdata) && owner == "host.test" &&
        rdata == std::vector<uint8_t>({192, 0, 2, 80}) && answerPos == aReply.size(), "A RR owner, type, class, RDLENGTH, address and packet length");

  check(gDnsRewrites.add("v6.test", "AAAA", "2001:db8::80", false, true), "wire fixture AAAA");
  qEnd = makeQuery(wire, "v6.test", DNS_REWRITE_AAAA);
  check(wire.tryHandleDnsRewrite(client, 53000, 0x3a7c, "v6.test", DNS_REWRITE_AAAA, 1, qEnd, qEnd, false, 1000),
        "real resolver handles AAAA query");
  const auto &aaaaReply = wire.clientUdp.lastPacket;
  answerPos = static_cast<size_t>(qEnd); owner.clear(); rdata.clear();
  check(aaaaReply[7] == 1 && answerAt(aaaaReply, answerPos, DNS_REWRITE_AAAA, owner, rdata) &&
        owner == "v6.test" && rdata.size() == 16 && answerPos == aaaaReply.size(), "AAAA reply count, owner, length and packet bounds");
  check(rdata.size() == 16 && rdata[0] == 0x20 && rdata[1] == 0x01 && rdata[2] == 0x0d && rdata[3] == 0xb8, "AAAA RDATA bytes");

  qEnd = makeQuery(wire, "host.test", DNS_REWRITE_AAAA);
  check(wire.tryHandleDnsRewrite(client, 53000, 0x3a7c, "host.test", DNS_REWRITE_AAAA, 1, qEnd, qEnd, false, 1000),
        "real resolver handles NODATA");
  check(wire.clientUdp.lastPacket.size() == static_cast<size_t>(qEnd) && wire.clientUdp.lastPacket[7] == 0 &&
        wire.clientUdp.lastPacket[2] == 0x81, "NODATA is NOERROR with zero answers");

  check(gDnsRewrites.add("wild.test", "A", "192.0.2.81", true, true), "wire fixture wildcard");
  qEnd = makeQuery(wire, "a.b.wild.test", DNS_REWRITE_A);
  check(wire.tryHandleDnsRewrite(client, 53000, 0x3a7c, "a.b.wild.test", 1, 1, qEnd, qEnd, false, 1000),
        "real resolver handles recursive wildcard");
  check(wire.clientUdp.lastPacket[7] == 1 && wire.clientUdp.lastPacket.back() == 81, "wildcard yields configured A");

  check(gDnsRewrites.add("deep.wild.test", "A", "192.0.2.82", true, true), "wire fixture specific wildcard");
  check(gDnsRewrites.add("exact.deep.wild.test", "A", "192.0.2.83", false, true), "wire fixture exact");
  qEnd = makeQuery(wire, "x.deep.wild.test", DNS_REWRITE_A);
  wire.tryHandleDnsRewrite(client, 53000, 0x3a7c, "x.deep.wild.test", 1, 1, qEnd, qEnd, false, 1000);
  check(wire.clientUdp.lastPacket.back() == 82, "real resolver chooses most-specific wildcard");
  qEnd = makeQuery(wire, "exact.deep.wild.test", DNS_REWRITE_A);
  wire.tryHandleDnsRewrite(client, 53000, 0x3a7c, "exact.deep.wild.test", 1, 1, qEnd, qEnd, false, 1000);
  check(wire.clientUdp.lastPacket.back() == 83, "real resolver chooses exact over wildcard");

  check(gDnsRewrites.add("alias.test", "CNAME", "mid.test", false, true), "wire fixture CNAME 1");
  check(gDnsRewrites.add("mid.test", "CNAME", "final.test", false, true), "wire fixture CNAME 2");
  check(gDnsRewrites.add("final.test", "A", "192.0.2.84", false, true), "wire fixture CNAME terminal A");
  qEnd = makeQuery(wire, "alias.test", DNS_REWRITE_A);
  check(wire.tryHandleDnsRewrite(client, 53000, 0x3a7c, "alias.test", 1, 1, qEnd, qEnd, false, 1000),
        "real resolver handles local CNAME chain");
  check(wire.clientUdp.lastPacket[6] == 0 && wire.clientUdp.lastPacket[7] == 3, "local chain has two CNAMEs plus A");

  check(gDnsRewrites.add("outside-alias.test", "CNAME", "outside.test", false, true), "wire fixture external CNAME");
  qEnd = makeQuery(wire, "outside-alias.test", DNS_REWRITE_A);
  wire.forwarded = false; wire.upstreamQuery.clear(); wire.rewritePrefix.clear();
  check(wire.tryHandleDnsRewrite(client, 53000, 0x3a7c, "outside-alias.test", 1, 1, qEnd, qEnd, false, 1000),
        "real resolver handles CNAME upstream branch");
  check(wire.forwarded && wire.forwardedQtype == 1 && wire.forwardedDomain == "outside-alias.test", "CNAME forwarded to existing UDP seam");
  char upstreamName[128] = {}; size_t consumed = 0;
  check(HostDnsHarness::decodeWireName(wire.upstreamQuery.data(), wire.upstreamQuery.size(), 12,
                                      upstreamName, sizeof(upstreamName), consumed) &&
        std::strcmp(upstreamName, "outside.test") == 0, "upstream query name is CNAME target");
  uint8_t upstreamReply[128] = {};
  upstreamReply[0] = 0x55; upstreamReply[1] = 0xaa; upstreamReply[2] = 0x81; upstreamReply[3] = 0x80;
  upstreamReply[5] = 1; upstreamReply[7] = 1;
  size_t upstreamPos = 12;
  check(HostDnsHarness::appendWireName(upstreamReply, sizeof(upstreamReply), upstreamPos, "outside.test"), "build upstream reply question name");
  upstreamReply[upstreamPos++] = 0; upstreamReply[upstreamPos++] = 1; upstreamReply[upstreamPos++] = 0; upstreamReply[upstreamPos++] = 1;
  upstreamReply[upstreamPos++] = 0xc0; upstreamReply[upstreamPos++] = 0x0c;
  upstreamReply[upstreamPos++] = 0; upstreamReply[upstreamPos++] = 1; upstreamReply[upstreamPos++] = 0; upstreamReply[upstreamPos++] = 1;
  upstreamReply[upstreamPos++] = 0; upstreamReply[upstreamPos++] = 0; upstreamReply[upstreamPos++] = 0; upstreamReply[upstreamPos++] = 30;
  upstreamReply[upstreamPos++] = 0; upstreamReply[upstreamPos++] = 4;
  upstreamReply[upstreamPos++] = 192; upstreamReply[upstreamPos++] = 0; upstreamReply[upstreamPos++] = 2; upstreamReply[upstreamPos++] = 90;
  uint8_t composed[DNS_MAX_PACKET] = {}; uint16_t composedLen = 0;
  check(wire.composeRewriteUpstreamReply(wire.rewritePrefix.data(), static_cast<uint16_t>(wire.rewritePrefix.size()),
                                         upstreamReply, static_cast<uint16_t>(upstreamPos), 0x3a7c, DNS_REWRITE_A,
                                         "outside.test", composed, composedLen), "real upstream composer accepts matching reply");
  check(composedLen > wire.rewritePrefix.size() && composed[0] == 0x3a && composed[1] == 0x7c &&
        composed[6] == 0 && composed[7] == 2, "composed reply restores client ID and declares local CNAME plus upstream A");
  std::vector<uint8_t> composedPacket(composed, composed + composedLen);
  size_t composedPos = static_cast<size_t>(qEnd); std::string composedOwner; std::vector<uint8_t> composedRdata;
  check(answerAt(composedPacket, composedPos, DNS_REWRITE_CNAME, composedOwner, composedRdata) &&
        composedOwner == "outside-alias.test", "composed reply retains local CNAME RR");
  char composedTarget[DNS_REWRITE_NAME_MAX + 1] = {}; size_t targetConsumed = 0;
  check(HostDnsHarness::decodeWireName(composedRdata.data(), composedRdata.size(), 0,
                                       composedTarget, sizeof(composedTarget), targetConsumed) &&
        std::strcmp(composedTarget, "outside.test") == 0, "composed local CNAME points at upstream target");
  check(answerAt(composedPacket, composedPos, DNS_REWRITE_A, composedOwner, composedRdata) &&
        composedOwner == "outside.test" && composedRdata == std::vector<uint8_t>({192, 0, 2, 90}) &&
        composedPos == composedPacket.size(), "composed upstream A RR follows CNAME with valid bounds");
  check(!wire.composeRewriteUpstreamReply(wire.rewritePrefix.data(), static_cast<uint16_t>(wire.rewritePrefix.size()),
                                          upstreamReply, 15, 0x3a7c, DNS_REWRITE_A, "outside.test",
                                          composed, composedLen), "truncated upstream reply rejected");

  check(gDnsRewrites.add("a.test", "CNAME", "b.test", false, true), "wire fixture loop edge");
  check(!gDnsRewrites.add("b.test", "CNAME", "a.test", false, true), "real store rejects loop edge");
  qEnd = makeQuery(wire, "missing.test", DNS_REWRITE_A);
  check(!wire.tryHandleDnsRewrite(client, 53000, 0x3a7c, "missing.test", 1, 1, qEnd, qEnd, false, 1000),
        "unmatched query returns to ordinary cache/upstream path");

  qEnd = makeQuery(wire, "host.test", DNS_REWRITE_A, 1, 0x01, 0, 2);
  check(wire.tryHandleDnsRewrite(client, 53000, 0x3a7c, "host.test", 1, 1, qEnd, qEnd, false, 1000),
        "malformed question gets local format error");
  check((wire.clientUdp.lastPacket[3] & 0x0f) == 1, "malformed question RCODE FORMERR");
  qEnd = makeQuery(wire, "host.test", DNS_REWRITE_A, 3);
  check(!wire.tryHandleDnsRewrite(client, 53000, 0x3a7c, "host.test", DNS_REWRITE_A, 3, qEnd, qEnd, false, 1000),
        "non-IN query class does not enter rewrite resolver");
  qEnd = makeQuery(wire, "host.test", DNS_REWRITE_A, 1, 0x80, 0);
  check(wire.tryHandleDnsRewrite(client, 53000, 0x3a7c, "host.test", DNS_REWRITE_A, 1, qEnd, qEnd, false, 1000) &&
        (wire.clientUdp.lastPacket[3] & 0x0f) == 1, "response-bit query rejected by packet validator");
  uint8_t truncated[14] = {0}; char parsed[128] = {}; uint16_t qt=0,qc=0; int parsedEnd=0;
  check(!wire.parseQuestion(truncated, sizeof(truncated), parsed, sizeof(parsed), qt, qc, parsedEnd), "truncated query name rejected");
  uint8_t compressed[18] = {0}; compressed[5]=1; compressed[12]=0xc0; compressed[13]=0x0c;
  check(!wire.parseQuestion(compressed, sizeof(compressed), parsed, sizeof(parsed), qt, qc, parsedEnd), "compressed query question rejected");

  uint8_t guarded[10]; std::memset(guarded, 0x5a, sizeof(guarded)); size_t pos = 1;
  check(!HostDnsHarness::appendWireName(guarded + 1, 4, pos, "long.test") &&
        guarded[0] == 0x5a && guarded[5] == 0x5a, "wire-name writer respects output bound canaries");
}

static void testProductionCacheInvalidation() {
  HostDnsHarness wire;
  std::memset(wire.cache, 0xA5, sizeof(wire.cache));
  wire.clearCache();
  bool allZero = true;
  const uint8_t *bytes = reinterpret_cast<const uint8_t *>(wire.cache);
  for (size_t i = 0; i < sizeof(wire.cache); ++i) if (bytes[i] != 0) allZero = false;
  check(allZero, "production clearCache clears every cache byte");
}

int main() {
  WSADATA data{}; WSAStartup(MAKEWORD(2, 2), &data);
  testValidationAndLookup();
  testCnameValidationAndCapacity();
  testPersistence();
  testRealDnsWirePath();
  testProductionCacheInvalidation();
  WSACleanup();
  std::printf("RESULT passed=%d failed=%d\n", passed, failed);
  return failed == 0 ? 0 : 1;
}

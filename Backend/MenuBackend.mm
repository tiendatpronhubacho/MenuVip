// ============================================================
//  MenuBackend.mm — client auth (License Key) + fetch offsets
//  cho ffvnmenu.dylib (FF VN 1.135.1 / OB56).
//
//  Backend: ffvn-menu-all/backend (xem backend/README-VN.md)
//    POST {server}/api/menu/auth       { licenseKey, deviceId, version }
//    GET  {server}/api/menu/offsets    -> { ok, symbols: { name: "0x..." } }
// ============================================================
#import <Foundation/Foundation.h>
#include <dispatch/dispatch.h>
#include <mutex>
#include <string>
#include <unordered_map>
#include <cstdlib>
#include <cctype>

#include "MenuBackend.h"

namespace MenuBackend {

const char *const kDefaultServerURL = "https://ipa-device-server.dat1888haizz.workers.dev";

namespace {

std::mutex g_mu;
bool g_inited = false;
bool g_authed = false;
bool g_busy = false;
bool g_offsetsUpdated = false;
std::string g_serverURL;
std::string g_licenseKey;
std::string g_label;
std::string g_status = "Chua dang nhap";
std::string g_offsetsVersion = "1.135.1";
std::unordered_map<std::string, uint64_t> g_offsets;   // gia tri dang dung
std::unordered_map<std::string, uint64_t> g_overrides; // chi nhung symbol da sua
uint32_t g_offsetsRevision = 1;

// Bang offset mac dinh 1.135.1 (34 symbol) — nhung thang vao dylib
// (trung voi menu/config/offsets_11351.json -> new).
struct DefOffset { const char *name; uint64_t value; };
const DefOffset kDefaultOffsets[] = {
    {"GetHp", 0x5B8FB50ULL},
    {"Curent_Match", 0x5DB3C60ULL},
    {"GetLocalPlayer", 0x5DB40F4ULL},
    {"GetHeadPositions", 0x5BB1A48ULL},
    {"get_position", 0x8D99E30ULL},
    {"Component_GetTransform", 0x8D8A914ULL},
    {"get_camera", 0x8D343ACULL},
    {"WorldToViewpoint", 0x8D339B8ULL},
    {"get_isVisible", 0x5DE35E0ULL},
    {"get_isLocalTeam", 0x5DB497CULL},
    {"get_IsDieing", 0x5AFF090ULL},
    {"get_MaxHP", 0x5AF1864ULL},
    {"get_IsGod", 0x5AD7038ULL},
    {"GetForward", 0x8D9A750ULL},
    {"set_aim", 0x5B180F8ULL},
    {"get_IsSighting", 0x5B0B1D4ULL},
    {"get_IsFiring", 0x5B011A8ULL},
    {"name", 0x5B1180CULL},
    {"get_gameObject", 0x8D8A964ULL},
    {"GetWeaponOnHand1", 0x5AF55B0ULL},
    {"Transform_INTERNAL_GetPosition", 0x8D99E30ULL},
    {"Transform_INTERNAL_SetPosition", 0x8D99EF8ULL},
    {"Transform_INTERNAL_SetRotation", 0x8D9A1F8ULL},
    {"Player_GetHeadCollider", 0x5B160C0ULL},
    {"Physics_Raycast", 0x695BD90ULL},
    {"_newHipMods", 0x5BB1BF8ULL},
    {"_GetLeftAnkleTF", 0x5BB2040ULL},
    {"_GetRightAnkleTF", 0x5BB214CULL},
    {"_GetLeftToeTF", 0x5BB2258ULL},
    {"_GetRightToeTF", 0x5BB2370ULL},
    {"_getLeftHandTF", 0x5B17090ULL},
    {"_getRightHandTF", 0x5B17194ULL},
    {"_getLeftForeArmTF", 0x5B17298ULL},
    {"_getRightForeArmTF", 0x5B1739CULL},
};
const size_t kDefaultOffsetCount = sizeof(kDefaultOffsets) / sizeof(kDefaultOffsets[0]);

const uint64_t defaultOf(const std::string &name) {
    for (size_t i = 0; i < kDefaultOffsetCount; i++) {
        if (name == kDefaultOffsets[i].name) return kDefaultOffsets[i].value;
    }
    return 0;
}

bool isKnownOffset(const std::string &name) {
    for (size_t i = 0; i < kDefaultOffsetCount; i++) {
        if (name == kDefaultOffsets[i].name) return true;
    }
    return false;
}

// Goi khi dang giu g_mu: nap lai defaults + overrides.
void rebuildOffsets_locked() {
    g_offsets.clear();
    for (size_t i = 0; i < kDefaultOffsetCount; i++) {
        g_offsets[kDefaultOffsets[i].name] = kDefaultOffsets[i].value;
    }
    for (auto &kv : g_overrides) {
        if (isKnownOffset(kv.first) && kv.second) g_offsets[kv.first] = kv.second;
    }
}

NSString *const kDefaultsURL     = @"FFVNBackendURL";
NSString *const kDefaultsKey     = @"FFVNBackendLicenseKey";
NSString *const kDefaultsDevice  = @"FFVNBackendDeviceID";
NSString *const kDefaultsOffsets = @"FFVNOffsetsOverrides";

std::string trimStd(const std::string &s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace((unsigned char)s[a])) a++;
    while (b > a && std::isspace((unsigned char)s[b - 1])) b--;
    return s.substr(a, b - a);
}

NSString *nsFromStd(const std::string &s) {
    return [[NSString alloc] initWithBytes:s.data() length:s.size() encoding:NSUTF8StringEncoding];
}

std::string stdFromNS(NSString *s) {
    if (!s) return std::string();
    const char *c = [s UTF8String];
    return c ? std::string(c) : std::string();
}

std::string normalizedServerURL(const std::string &in) {
    std::string u = trimStd(in);
    while (!u.empty() && u.back() == '/') u.pop_back();
    if (u.empty()) u = kDefaultServerURL;
    if (u.rfind("http://", 0) != 0 && u.rfind("https://", 0) != 0) u = "https://" + u;
    return u;
}

// HTTP dong bo (chay trong background queue). Tra ve body text hoac nil.
NSString *httpCall(NSString *method, NSString *urlString, NSString *jsonBody, long *outStatus) {
    if (outStatus) *outStatus = 0;
    NSURL *url = [NSURL URLWithString:urlString];
    if (!url) return nil;

    NSMutableURLRequest *req = [NSMutableURLRequest requestWithURL:url];
    req.HTTPMethod = method;
    req.timeoutInterval = 12.0;
    [req setValue:@"application/json" forHTTPHeaderField:@"Accept"];
    [req setValue:@"ffvn-menu/1.135.1" forHTTPHeaderField:@"User-Agent"];
    if (jsonBody) {
        req.HTTPBody = [jsonBody dataUsingEncoding:NSUTF8StringEncoding];
        [req setValue:@"application/json; charset=utf-8" forHTTPHeaderField:@"Content-Type"];
    }

    __block NSData *respData = nil;
    __block long status = 0;
    dispatch_semaphore_t sem = dispatch_semaphore_create(0);
    NSURLSessionDataTask *task = [[NSURLSession sharedSession] dataTaskWithRequest:req
        completionHandler:^(NSData *data, NSURLResponse *response, NSError *error) {
            respData = data;
            if ([response isKindOfClass:[NSHTTPURLResponse class]]) {
                status = (long)[(NSHTTPURLResponse *)response statusCode];
            }
            dispatch_semaphore_signal(sem);
        }];
    [task resume];
    dispatch_semaphore_wait(sem, dispatch_time(DISPATCH_TIME_NOW, 15 * NSEC_PER_SEC));
    if (outStatus) *outStatus = status;
    if (!respData) return nil;
    return [[NSString alloc] initWithData:respData encoding:NSUTF8StringEncoding];
}

NSDictionary *parseJSON(NSString *text) {
    if (!text) return nil;
    NSData *data = [text dataUsingEncoding:NSUTF8StringEncoding];
    if (!data) return nil;
    id obj = [NSJSONSerialization JSONObjectWithData:data options:0 error:nil];
    return [obj isKindOfClass:[NSDictionary class]] ? (NSDictionary *)obj : nil;
}

std::string authErrorText(NSString *code) {
    std::string c = stdFromNS(code);
    if (c == "license_invalid") return "License key khong dung";
    if (c == "license_revoked") return "License da bi khoa";
    if (c == "license_expired") return "License da het han";
    if (c == "server_locked") return "Server dang khoa";
    if (c == "server_maintenance") return "Server dang bao tri";
    if (c == "admin_token_not_configured") return "Server chua cau hinh ADMIN_TOKEN";
    if (c == "upstream_unreachable" || c == "upstream_http_401" || c == "upstream_http_403" || c == "upstream_http_404")
        return "Server khong phan hoi (kiem tra URL / token)";
    return c.empty() ? std::string("Dang nhap that bai") : c;
}

void saveLicenseKey(const std::string &key) {
    [[NSUserDefaults standardUserDefaults] setObject:nsFromStd(key) forKey:kDefaultsKey];
    [[NSUserDefaults standardUserDefaults] synchronize];
}

// Luu bang offset da sua xuong NSUserDefaults (nhan snapshot, khong giu lock).
void persistOverrides(const std::unordered_map<std::string, uint64_t> &ov) {
    NSMutableDictionary *d = [NSMutableDictionary dictionary];
    for (auto &kv : ov) {
        if (!kv.second) continue;
        NSString *name = nsFromStd(kv.first);
        if (!name) continue;
        [d setObject:[NSString stringWithFormat:@"0x%llX", (unsigned long long)kv.second] forKey:name];
    }
    NSUserDefaults *defs = [NSUserDefaults standardUserDefaults];
    if ([d count] == 0) {
        [defs removeObjectForKey:kDefaultsOffsets];
    } else {
        NSData *data = [NSJSONSerialization dataWithJSONObject:d options:0 error:nil];
        NSString *s = data ? [[NSString alloc] initWithData:data encoding:NSUTF8StringEncoding] : nil;
        if (s) [defs setObject:s forKey:kDefaultsOffsets];
        else [defs removeObjectForKey:kDefaultsOffsets];
    }
    [defs synchronize];
}

std::unordered_map<std::string, uint64_t> loadStoredOverrides() {
    std::unordered_map<std::string, uint64_t> out;
    NSUserDefaults *defs = [NSUserDefaults standardUserDefaults];
    NSString *s = [defs stringForKey:kDefaultsOffsets];
    if (!s || !s.length) return out;
    NSDictionary *j = parseJSON(s);
    if (!j) return out;
    for (NSString *name in j) {
        id v = [j objectForKey:name];
        uint64_t val = 0;
        if ([v isKindOfClass:[NSString class]]) val = strtoull([(NSString *)v UTF8String], NULL, 0);
        else if ([v isKindOfClass:[NSNumber class]]) val = [(NSNumber *)v unsignedLongLongValue];
        std::string n = stdFromNS(name);
        if (val && isKnownOffset(n)) out[n] = val;
    }
    return out;
}

} // namespace

// --------------------------------------------------------------------------

void init() {
    bool autoLogin = false;
    std::string key;
    auto storedOverrides = std::unordered_map<std::string, uint64_t>();
    {
        std::lock_guard<std::mutex> lk(g_mu);
        if (g_inited) return;
        g_inited = true;

        NSUserDefaults *defs = [NSUserDefaults standardUserDefaults];
        NSString *u = [defs stringForKey:kDefaultsURL];
        g_serverURL = normalizedServerURL(u && u.length ? stdFromNS(u) : std::string(kDefaultServerURL));

        NSString *k = [defs stringForKey:kDefaultsKey];
        g_licenseKey = trimStd(stdFromNS(k));
        g_status = g_licenseKey.empty() ? "Chua dang nhap" : "Cho dang nhap...";
        if (!g_licenseKey.empty()) {
            autoLogin = true;
            key = g_licenseKey;
        }
        storedOverrides = loadStoredOverrides();
        g_overrides = storedOverrides;
        rebuildOffsets_locked();
        g_offsetsRevision++;
    }
    if (autoLogin) login(key);
}

void setServerURL(const std::string &url) {
    std::string u = normalizedServerURL(url);
    {
        std::lock_guard<std::mutex> lk(g_mu);
        g_serverURL = u;
        rebuildOffsets_locked();
        g_offsetsRevision++;
    }
    [[NSUserDefaults standardUserDefaults] setObject:nsFromStd(u) forKey:kDefaultsURL];
    [[NSUserDefaults standardUserDefaults] synchronize];
}

std::string serverURL() {
    std::lock_guard<std::mutex> lk(g_mu);
    return g_serverURL.empty() ? std::string(kDefaultServerURL) : g_serverURL;
}

std::string deviceId() {
    NSUserDefaults *defs = [NSUserDefaults standardUserDefaults];
    NSString *v = [defs stringForKey:kDefaultsDevice];
    if (!v || !v.length) {
        v = [[NSUUID UUID] UUIDString];
        [defs setObject:v forKey:kDefaultsDevice];
        [defs synchronize];
    }
    return stdFromNS(v);
}

std::string savedLicenseKey() {
    std::lock_guard<std::mutex> lk(g_mu);
    return g_licenseKey;
}

std::string label() {
    std::lock_guard<std::mutex> lk(g_mu);
    return g_label;
}

std::string status() {
    std::lock_guard<std::mutex> lk(g_mu);
    return g_status;
}

std::string offsetsVersion() {
    std::lock_guard<std::mutex> lk(g_mu);
    return g_offsetsVersion;
}

bool isAuthed() {
    std::lock_guard<std::mutex> lk(g_mu);
    return g_authed;
}

bool isBusy() {
    std::lock_guard<std::mutex> lk(g_mu);
    return g_busy;
}

bool consumeOffsetsUpdated() {
    std::lock_guard<std::mutex> lk(g_mu);
    bool v = g_offsetsUpdated;
    g_offsetsUpdated = false;
    return v;
}

void logout() {
    {
        std::lock_guard<std::mutex> lk(g_mu);
        g_authed = false;
        g_licenseKey.clear();
        g_label.clear();
        g_status = "Da dang xuat";
    }
    [[NSUserDefaults standardUserDefaults] removeObjectForKey:kDefaultsKey];
    [[NSUserDefaults standardUserDefaults] synchronize];
}

void login(const std::string &licenseKeyInput) {
    std::string key = trimStd(licenseKeyInput);
    if (key.size() < 8) {
        std::lock_guard<std::mutex> lk(g_mu);
        g_status = "License Key khong hop le";
        return;
    }

    std::string base;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        if (g_busy) return;
        g_busy = true;
        g_authed = false;
        g_label.clear();
        g_status = "Dang xac thuc...";
        base = g_serverURL.empty() ? std::string(kDefaultServerURL) : g_serverURL;
    }

    std::string dev = deviceId();

    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        NSDictionary *payload = @{
            @"licenseKey": nsFromStd(key),
            @"deviceId": nsFromStd(dev),
            @"version": @"1.135.1",
        };
        NSData *bodyData = [NSJSONSerialization dataWithJSONObject:payload options:0 error:nil];
        NSString *bodyStr = bodyData ? [[NSString alloc] initWithData:bodyData encoding:NSUTF8StringEncoding] : nil;
        NSString *urlStr = [NSString stringWithFormat:@"%@/api/menu/auth", nsFromStd(base)];

        long httpStatus = 0;
        NSString *text = httpCall(@"POST", urlStr, bodyStr, &httpStatus);
        NSDictionary *j = parseJSON(text);

        bool ok = [[j objectForKey:@"ok"] boolValue];
        bool allowed = [[j objectForKey:@"allowed"] boolValue];

        if (j && ok && allowed) {
            std::string lbl = stdFromNS([j objectForKey:@"label"]);
            saveLicenseKey(key);
            {
                std::lock_guard<std::mutex> lk(g_mu);
                g_authed = true;
                g_licenseKey = key;
                g_label = lbl;
                g_busy = false;
                g_status = lbl.empty() ? std::string("Da dang nhap") : ("Da dang nhap: " + lbl);
            }
            refreshOffsets();
            return;
        }

        std::string errText;
        if (!j) {
            errText = (httpStatus == 0) ? std::string("Khong ket noi duoc server") : ("Server loi HTTP " + std::to_string(httpStatus));
        } else if (!ok) {
            std::string code = stdFromNS([j objectForKey:@"error"]);
            errText = code.empty() ? std::string("Dang nhap that bai") : authErrorText([j objectForKey:@"error"]);
            std::string detail = stdFromNS([j objectForKey:@"detail"]);
            if (!detail.empty() && code == "upstream_unreachable") errText = "Server goc khong phan hoi";
        } else {
            errText = authErrorText([j objectForKey:@"error"]);
            std::string modal = stdFromNS([j objectForKey:@"modal"]);
            if (!modal.empty()) errText = modal;
        }

        {
            std::lock_guard<std::mutex> lk(g_mu);
            g_authed = false;
            g_busy = false;
            g_status = errText;
        }
    });
}

void refreshOffsets() {
    std::string base;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        base = g_serverURL.empty() ? std::string(kDefaultServerURL) : g_serverURL;
    }

    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        NSString *urlStr = [NSString stringWithFormat:@"%@/api/menu/offsets?version=11351", nsFromStd(base)];
        long httpStatus = 0;
        NSString *text = httpCall(@"GET", urlStr, nil, &httpStatus);
        NSDictionary *j = parseJSON(text);
        NSDictionary *syms = [j objectForKey:@"symbols"];

        if (!j || ![[j objectForKey:@"ok"] boolValue] || ![syms isKindOfClass:[NSDictionary class]]) {
            std::lock_guard<std::mutex> lk(g_mu);
            g_busy = false;
            if (g_status.find("Da dang nhap") == 0) g_status = "Khong tai duoc offsets";
            return;
        }

        std::unordered_map<std::string, uint64_t> fresh;
        for (NSString *name in syms) {
            id v = [syms objectForKey:name];
            uint64_t value = 0;
            if ([v isKindOfClass:[NSString class]]) {
                value = strtoull([(NSString *)v UTF8String], NULL, 0);
            } else if ([v isKindOfClass:[NSNumber class]]) {
                value = [(NSNumber *)v unsignedLongLongValue];
            }
            if (value != 0) {
                fresh[stdFromNS(name)] = value;
            }
        }

        std::string ver = stdFromNS([j objectForKey:@"version"]);
        std::unordered_map<std::string, uint64_t> ovSnap;
        bool changed = false;

        {
            std::lock_guard<std::mutex> lk(g_mu);
            if (!fresh.empty()) {
                g_overrides.clear();
                for (auto &kv : fresh) {
                    if (!isKnownOffset(kv.first) || !kv.second) continue;
                    if (kv.second != defaultOf(kv.first)) g_overrides[kv.first] = kv.second;
                }
                rebuildOffsets_locked();
                g_offsetsRevision++;
                g_offsetsUpdated = true;
                ovSnap = g_overrides;
                changed = true;
            }
            g_offsetsVersion = ver.empty() ? g_offsetsVersion : ver;
            g_busy = false;
            g_status = "Offsets " + g_offsetsVersion + ": " + std::to_string(g_offsets.size()) + " symbol";
        }
        if (changed) persistOverrides(ovSnap);
    });
}

uint64_t offsetValue(const char *symbol, uint64_t fallback) {
    if (!symbol) return fallback;
    std::lock_guard<std::mutex> lk(g_mu);
    if (g_offsets.empty()) return fallback;
    auto it = g_offsets.find(std::string(symbol));
    if (it == g_offsets.end() || it->second == 0) return fallback;
    return it->second;
}

// ---------------------------------------------------------------------------
//  Sua offset ngay trong menu (khong can server / khong can build lai dylib)
// ---------------------------------------------------------------------------

std::vector<OffsetRow> offsetRows() {
    std::lock_guard<std::mutex> lk(g_mu);
    std::vector<OffsetRow> out;
    out.reserve(kDefaultOffsetCount);
    for (size_t i = 0; i < kDefaultOffsetCount; i++) {
        OffsetRow r;
        r.name = kDefaultOffsets[i].name;
        r.defaultValue = kDefaultOffsets[i].value;
        auto it = g_offsets.find(r.name);
        r.value = (it != g_offsets.end() && it->second) ? it->second : r.defaultValue;
        r.overridden = (g_overrides.find(r.name) != g_overrides.end());
        out.push_back(r);
    }
    return out;
}

uint32_t offsetsRevision() {
    std::lock_guard<std::mutex> lk(g_mu);
    return g_offsetsRevision;
}

bool setOffsetValue(const char *symbol, uint64_t value) {
    if (!symbol || !*symbol) return false;
    std::string name(symbol);
    if (!isKnownOffset(name) || value == 0) return false;
    std::lock_guard<std::mutex> lk(g_mu);
    if (value == defaultOf(name)) g_overrides.erase(name);
    else g_overrides[name] = value;
    g_offsets[name] = value;
    g_offsetsRevision++;
    g_offsetsUpdated = true;
    return true;
}

void saveOffsets() {
    std::unordered_map<std::string, uint64_t> snap;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        rebuildOffsets_locked();
        snap = g_overrides;
        g_offsetsRevision++;
        g_offsetsUpdated = true;
    }
    persistOverrides(snap);
}

void resetOffsets() {
    {
        std::lock_guard<std::mutex> lk(g_mu);
        g_overrides.clear();
        rebuildOffsets_locked();
        g_offsetsRevision++;
        g_offsetsUpdated = true;
    }
    persistOverrides(std::unordered_map<std::string, uint64_t>());
}

} // namespace MenuBackend

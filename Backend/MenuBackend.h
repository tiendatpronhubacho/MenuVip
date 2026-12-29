#ifndef FFVN_MENU_BACKEND_H
#define FFVN_MENU_BACKEND_H

#include <cstdint>
#include <string>
#include <vector>

// ============================================================
//  MenuBackend — auth (License Key) + offsets runtime + sua offset
//  nam ngay trong ffvnmenu.dylib (1 ban dylib duy nhat).
//    - Bang offset mac dinh 1.135.1 (34 symbol) nam trong code.
//    - Sua truc tiep trong tab "Offsets" cua menu, luu NSUserDefaults.
//    - Neu co Server URL / License Key: tai offsets tu server (/api/menu/offsets).
// ============================================================
namespace MenuBackend {

struct OffsetRow {
    std::string name;
    uint64_t value;        // gia tri dang dung
    uint64_t defaultValue; // gia tri mac dinh 1.135.1
    bool overridden;       // true = da sua (khac mac dinh)
};

// URL mac dinh (Cloudflare Worker). Doi duoc trong tab Backend (luu NSUserDefaults).
extern const char *const kDefaultServerURL;

void init();                              // goi 1 lan: doc cau hinh + offsets da luu + tu dang nhap neu da luu key
void setServerURL(const std::string &url); // luu URL backend
std::string serverURL();

std::string savedLicenseKey();
std::string deviceId();
std::string label();
std::string status();
std::string offsetsVersion();

void login(const std::string &licenseKey); // async
void logout();
void refreshOffsets();                     // async

bool isAuthed();
bool isBusy();
bool consumeOffsetsUpdated();              // true 1 lan sau khi offsets duoc nap xong

// Lay offset runtime theo ten symbol (vd "GetHp"); khong co thi tra fallback.
uint64_t offsetValue(const char *symbol, uint64_t fallback);

// --- Sua offset ngay trong menu ---
std::vector<OffsetRow> offsetRows();       // toan bo bang offset (mac dinh + da sua)
uint32_t offsetsRevision();                // tang moi lan bang offset doi (de UI lam moi o nhap)
bool setOffsetValue(const char *symbol, uint64_t value); // doi 1 symbol (0 = huy -> ve mac dinh)
void saveOffsets();                        // luu xuong NSUserDefaults + ap dung lai game_sdk
void resetOffsets();                       // xoa het sua -> ve 34 offset mac dinh + luu

} // namespace MenuBackend

#endif // FFVN_MENU_BACKEND_H

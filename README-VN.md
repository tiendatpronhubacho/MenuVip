# FF VN OB56 Menu (dylib) — Free Fire VN 1.135.1

Bản port của **Srouce-dylib-free (make by @qphungios)** sang **Free Fire VN 1.135.1 (OB56)**, bundle `com.garena.ffvn`.

Đây là đường **dylib** (chèn dylib vào IPA rồi ký) — không phụ thuộc IFix/GGP nữa, nên không bị chặn như đường assembly-patch.

---

## 1. Đã làm gì trong bản này

### a) Map lại toàn bộ offset theo dump 1.135.1

Tất cả offset cũ (bản global/OB cũ) đã được đối chiếu với `dump.cs` 1.135.1 và ghi vào
`config/offsets_11351.json`. Có tool kiểm chứng:

```
python3 tools/check_offsets.py dump.cs
# -> 34 khop / 0 lech
```

| Chức năng | Offset cũ | Offset 1.135.1 | Hàm trong dump |
|---|---|---|---|
| GetHp | 0x54A4CA4 | 0x5B8FB50 | Player::get_CurHP |
| Curent_Match | 0x5997610 | 0x5DB3C60 | GameFacade::CurrentMatch |
| GetLocalPlayer | 0x304E1A4 | 0x5DB40F4 | GameFacade::CurrentLocalPlayer |
| GetHeadPositions | 0x54C43D4 | 0x5BB1A48 | Player::GetHeadTF |
| get_position | 0x929B730 | 0x8D99E30 | Transform::get_position |
| Component_GetTransform | 0x9289418 | 0x8D8A914 | Component::get_transform |
| get_camera | 0x922F64C | 0x8D343AC | Camera::get_main |
| WorldToViewpoint | 0x922EFCC | 0x8D339B8 | Camera::WorldToViewportPoint |
| get_isVisible | 0x543737C | 0x5DE35E0 | AttackableEntity::IsVisible |
| get_isLocalTeam | 0x5450FE4 | 0x5DB497C | GameFacade::IsLocalTeammate |
| get_IsDieing | 0x5418A3C | 0x5AFF090 | Player::get_IsDieing |
| get_MaxHP | 0x54A4DB4 | 0x5AF1864 | Player::get_MaxHP |
| GetForward | 0x929C128 | 0x8D9A750 | Transform::get_forward |
| set_aim | 0x5433004 | 0x5B180F8 | Player::SetAimRotation |
| get_IsSighting | 0x5425F84 | 0x5B0B1D4 | Player::get_IsSighting |
| get_IsFiring | 0x541B560 | 0x5B011A8 | Player::IsFiring |
| name | 0x542D3A4 | 0x5B1180C | Player::get_NickName |
| get_gameObject | 0x9289468 | 0x8D8A964 | Component::get_gameObject |
| Transform_INTERNAL_GetPosition | 0x929B794 | 0x8D99E30 | Transform::get_position |
| Transform_INTERNAL_SetPosition | 0x929B86C | 0x8D99EF8 | Transform::set_position |
| Transform_INTERNAL_SetRotation | 0x929BBD0 | 0x8D9A1F8 | Transform::set_rotation |
| Player_GetHeadCollider | 0x54310FC | 0x5B160C0 | Player::get_HeadCollider |
| Physics_Raycast | 0x605C004 | 0x695BD90 | NCDPPPKFHHO::MOPLNHJHDOH |
| _newHipMods | 0x54C4584 | 0x5BB1BF8 | Player::GetHipTF |
| _GetLeftAnkleTF | 0x54C49D4 | 0x5BB2040 | Player::GetLeftAnkleTF |
| _GetRightAnkleTF | 0x54C4AE0 | 0x5BB214C | Player::GetRightAnkleTF |
| _GetLeftToeTF | 0x54C4BEC | 0x5BB2258 | Player::GetLeftToeTF |
| _GetRightToeTF | 0x54C4CF8 | 0x5BB2370 | Player::GetRightToeTF |
| _getLeftHandTF | 0x54320D8 | 0x5B17090 | Player::get_LeftHandTF |
| _getRightHandTF | 0x54321DC | 0x5B17194 | Player::get_RightHandTF |
| _getLeftForeArmTF | 0x54322E0 | 0x5B17298 | Player::get_LeftForeArmTF |
| _getRightForeArmTF | 0x54323E4 | 0x5B1739C | Player::get_RightForeArmTF |

### b) Sửa code cho khớp chữ ký mới (không chỉ đổi số)

- `IsGod`: field `0xFAC` không còn là bool (giờ là ResourceID) → gọi `Player::get_IsGod()` (0x5AD7038).
- `Player::SetAimRotation(Quaternion, bool = true)` có thêm cờ bool → gọi `set_aim(player, quat, true)`.
- `Transform::get_position` trả `Vector3` theo giá trị (không phải tham số out) → viết lại
  `Transform_INTERNAL_GetPosition` / `Transform_GetPosition`.
- `Match` (class `HGLGCJPLLHH`) đổi layout: `0x148` giờ là `Dictionary<byte, Player>`,
  thêm 2 `List<Player>` ở `0x158` và `0x160` → gom cả 3 nguồn, lọc trùng (`CollectPlayers`).
  (Các `Dictionary<HMGPJFPFGNN, Player>` ở 0x128..0x150 có key 24 byte nên không dùng template key 8 byte được.)
- `IsLocalTeam` → `GameFacade::IsLocalTeammate(Player)` (static, 1 tham số).
- `WorldToViewpoint` → `Camera::WorldToViewportPoint(Vector3, MonoOrStereoscopicEye)`.
- `get_camera` → `Camera::get_main()`.
- `IsVisible` nằm ở class cha `AttackableEntity` (không phải `Player`).
- `get_isVisible` / `get_isLocalTeam` / `set_aim`... vẫn giữ nguyên tên biến trong `game_sdk_t`,
  chỉ pointer đổi → phần menu/ESP/aimbot phía trên không phải sửa gì thêm.

### c) Đóng gói cho FF VN

- `TWEAK_NAME = ffvnmenu` → build ra `ffvnmenu.dylib`.
- `ffvnmenu.plist`: filter `com.garena.ffvn` (FF VN).
- `control`: `Package: com.ffvn.menuob56`, `Name: FF VN OB56 Menu`, version `3.0.0-ob56`.
- Bỏ đoạn check `VNTOOL.dylib` + `exit(0)` của tác giả gốc trong `Esp/PubgLoad.mm` (anti-piracy riêng của họ).
- Đổi tiêu đề menu / watermark sang FF VN OB56 1.135.1.
- Giữ nguyên menu tiếng Việt (2 thứ tiếng, mặc định `currentLang = 1`).

---

## 2. Build trên GitHub (không cần PC)

1. Tạo repo GitHub mới (public hoặc private đều được), đẩy toàn bộ thư mục này lên nhánh `main`:
   ```
   git init
   git add .
   git commit -m "FF VN OB56 menu"
   git branch -M main
   git remote add origin https://github.com/<user>/<repo>.git
   git push -u origin main
   ```
2. Vào tab **Actions** → workflow **Build FF VN OB56 Menu** tự chạy (macOS runner, Theos tự cài).
3. Chạy xong: tải ở mục **Artifacts**:
   - `ffvnmenu-deb` → file `.deb` (cho máy jailbreak / TrollStore có Filza)
   - `ffvnmenu-dylib` → `ffvnmenu.dylib` (để chèn vào IPA)

Muốn build lại bằng tay: **Actions → Build FF VN OB56 Menu → Run workflow**.

---

## 3. Cài trên iPhone không jailbreak (chỉ có iPhone)

Cần 1 trong các app ký được IPA: **ESign**, **Scarlet**, **TrollStore** (TrollStore thì không cần chứng chỉ) và **một IPA Free Fire VN 1.135.1** (`com.garena.ffvn`).

Cách chèn dylib vào IPA:

1. Lấy IPA FF VN 1.135.1 (IPA bản quyền của bạn / đã giải mã — bản decrypt như
   `com.garena.ffvn_1.135.1_decrypt_by_TTJB.ipa` dùng được).
2. Giải nén IPA → xem `Payload/FreeFireVN.app/`.
3. Copy `ffvnmenu.dylib` vào `Payload/FreeFireVN.app/` (ngang hàng với file chạy `FreeFireVN`).
4. Thêm dòng này vào `Payload/FreeFireVN.app/Info.plist` (trong dict gốc, trước `</dict>`):
   ```xml
   <key>Libraries</key>
   <array>
     <string>ffvnmenu.dylib</string>
   </array>
   ```
   (Nếu đã có sẵn key `Libraries` thì chỉ thêm `<string>ffvnmenu.dylib</string>` vào array đó.)
   *ESign có mục "Chèn dylib" tự làm bước 3+4.*
5. Nén lại thành `.zip` rồi đổi đuôi thành `.ipa`.
6. Mở ESign/Scarlet → Import IPA → Sign (chứng chỉ của bạn) → Install.

Mở menu: **chạm 2 ngón 2 lần** để mở, **chạm 3 ngón 2 lần** để ẩn (giữ nguyên của bản gốc, xem `Esp/PubgLoad.mm`).

> Lưu ý: dylib chỉ chạm tới `UnityFramework` của game, không cần để file trong
> `/Library/MobileSubstrate/...` (khi chèn vào IPA thì game tự `dlopen` dylib, plist filter không cần).

---

## 4. Kiểm chứng lại khi game update

Mỗi lần Garena ra bản mới, tên obfuscate đổi → offset đổi. Quy trình:

1. Có `dump.cs` của bản mới (Il2CppDumper từ UnityFramework + global-metadata.dat).
2. Tìm các hàm trong bảng trên (nhiều tên vẫn giữ: `get_IsDieing`, `get_MaxHP`, `CurrentMatch`,
   `get_position`, `get_transform`, `get_main`, `WorldToViewportPoint`, `get_GameCamera`...).
3. Sửa `config/offsets_11351.json` → chạy `python3 tools/check_offsets.py dump.cs` đến khi `0 lech`.
4. Cập nhật các offset tương ứng trong `Helper/Hooks.h` (`game_sdk_t::init`, các helper).
5. Push lên GitHub → Actions build lại.

---

## 5. Những chỗ cần lưu ý (nói thẳng)

- Mình **chưa chạy thử trên iPhone thật** — môi trường build ở đây không có macOS/Theos/iOS SDK,
  những gì kiểm được là: offset khớp dump.cs 1.135.1 (34/34), chữ ký hàm khớp, cấu trúc field
  của Match đã đổi đúng (0x148/0x158/0x160).
- `Physics_Raycast` (dùng cho Visible Check) chọn `NCDPPPKFHHO::MOPLNHJHDOH` (0x695BD90) — lớp này
  có 2 overload cùng chữ ký (MOPLNHJHDOH / LJGHCBPLEFD). Nếu Visible Check có vẻ sai
  (aim xuyên tường / không nhận địch sau tường) thì đổi sang `0x695C2C8` trong
  `Helper/Hooks.h` (`tanghinh::Physics_Raycast`).
- `CameraMain` đọc field `Player.MainCameraTransform` (0x460) — thay cho field 0x388 của bản cũ
  (0x388 giờ là `Dictionary<uint, ushort>`).
- Vì 0x148 giờ là `Dictionary<byte, Player>`, code gom thêm 2 list `0x158`/`0x160`; nếu một trong
  hai field đó không phải list player ở bản sau thì sẽ bị lọc bởi `get_MaxHP/IsLocalTeam`.
- `SetAimRotation` được gọi với `bool = true` (giá trị mặc định trong dump).

---

## 6. Tích hợp Monite/migul (bản trong ffvn-menu-all)

Đã thêm vào menu dylib (tab Main):

- **Target Priority**: Closest / Lowest HP (ưu tiên địch ít máu nhất).
- **Max Distance**: slider 20–500 m (thay số cứng 200/300 m trong aimbot).
- **Prediction**: dự đoán điểm ngắm theo vận tốc địch, slider 0–250 ms, chặn lệch tối đa 4 m.
- **Humanize**: lệch nhẹ ngẫu nhiên khi ngắm (tránh máy móc).
- Thêm checkbox cho các option ESP có sẵn biến: Outline, Off-screen Arrows (OOF), Circle Position, FOV Glow.
- Các option mới được lưu/đọc cùng `NSUserDefaults` (Save Settings).

Bảng offset chung: `config/offsets_11351.json` gồm 34 symbol dylib + 42 alias tên Monite → RVA 1.135.1.
Kiểm chứng:

```
python3 tools/check_offsets.py dump.cs
# -> 76 khop / 0 lech
```

---

## 7. MỘT BẢN DYLIB DUY NHẤT (29/12)

Toàn bộ đã gộp vào **một** project này — build ra **một** `ffvnmenu.dylib` duy nhất:

- Không còn tách `backend/`, `proxy/`, `monite-ref/` đi kèm. Chỉ cần push thư mục này lên GitHub → Actions ra 1 dylib.
- 34 offset 1.135.1 **nhúng thẳng** trong dylib (`Backend/MenuBackend.mm`), không có mạng vẫn chạy.
- Tab **Offsets** mới ngay trong menu:
  - Danh sách 34 symbol, sửa hex từng dòng (dòng đã sửa đổi màu vàng).
  - Ô `loc symbol...` để lọc nhanh theo tên.
  - `Luu` từng dòng / `Luu tat ca` → lưu vào máy (NSUserDefaults), gọi lại `game_sdk->init()` áp dụng ngay.
  - `Mac dinh` → xoá hết sửa, về 34 offset gốc 1.135.1.
  - `Server` → tải bảng offset từ server (`/api/menu/offsets`) nếu có dùng; tải xong tự lưu lại trong máy.
- Tab **Backend** (Server URL + License Key + Login) vẫn giữ — **tùy chọn**, không cần server vẫn dùng đủ menu + sửa offset.
- Upload nhỏ trong dylib: lần đầu mở tab Offsets, bảng offset lấy từ code; sửa xong lưu lại trong
  `NSUserDefaults` key `FFVNOffsetsOverrides` nên mở lại game vẫn còn.

Build: push repo (nội dung thư mục này ở gốc repo) → Actions `Build FF VN OB56 Menu` → artifact `ffvnmenu-dylib` (`ffvnmenu.dylib`).

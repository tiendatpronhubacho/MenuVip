# Kết quả kiểm tra — FF VN 1.135.1 (OB56) dylib menu

## 1. Đối chiếu offset với dump.cs 1.135.1

```
python3 tools/check_offsets.py dump.cs
-> 34 khop / 0 lech
```

Toàn bộ 34 symbol trong `config/offsets_11351.json` khớp đúng class + tên hàm + RVA của dump 1.135.1.

## 2. Những thay đổi chữ ký đã xử lý

- `Player::get_IsGod()` thay cho field `0xFAC` (field 0xFAC giờ là ResourceID).
- `Player::SetAimRotation(Quaternion, bool = True)` — `set_aim` truyền thêm `true`.
- `Transform::get_position / set_position / set_rotation` gọi trực tiếp (get_position trả Vector3 theo giá trị).
- `Match` (`HGLGCJPLLHH`) đổi layout player list:
  - `0x148` -> `Dictionary<byte, Player>` (đọc được bằng template key 8 byte)
  - `0x158`, `0x160` -> `List<Player>`
  - 0x128/0x130/0x140/0x150 là `Dictionary<HMGPJFPFGNN, Player>` — key 24 byte, KHÔNG đọc bằng template cũ.
  - `CollectPlayers()` gom 0x148 + 0x158 + 0x160, lọc trùng.
- `IsLocalTeam` -> `GameFacade::IsLocalTeammate(Player)` (static).
- `IsVisible` -> `AttackableEntity::IsVisible()`.
- `WorldToViewpoint` -> `Camera::WorldToViewportPoint(Vector3, MonoOrStereoscopicEye)`.
- `get_camera` -> `Camera::get_main()`.
- `CameraMain`: field `Player.MainCameraTransform` 0x460 (bản cũ 0x388; 0x388 giờ là Dictionary<uint, ushort>).

## 3. Chưa kiểm được ở đây

- Không build/chạy thử được vì môi trường không có macOS/Theos/iOS SDK — build sẽ chạy trên GitHub Actions (macOS runner).
- Chưa test trên máy thật/iPhone: ESP, aimbot, visible check cần kiểm trên game thực.
- `Physics_Raycast` dùng `NCDPPPKFHHO::MOPLNHJHDOH` (0x695BD90); lớp có overload cùng chữ ký
  `LJGHCBPLEFD` (0x695C2C8) — nếu visible check sai thì đổi 1 dòng.

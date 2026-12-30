# Lab 02: Quản lý con trỏ và thao tác bit

- Bài học HTML (VI ⇄ EN): https://thanh-ph08.github.io/embedded-01-c-cpp-fundamentals/02-pointers-bitops.html

## Chạy nhanh (Windows PowerShell)

```powershell
gcc -std=c11 -Wall -Wextra -O0 bitops_lab.c -o bitops_lab.exe
.\bitops_lab.exe
```

## Thí nghiệm tự thực hành

1. Thử thêm trường `uint16_t crc;` vào `BadPacket_t` và `GoodPacket_t`, in lại `sizeof` và `offsetof`.
2. Đổi `sim_gpio_set_mode` sang dùng `1u << 31` cho pin 15 (`AF`) — quan sát kết quả `0x80000000` (so sánh với `1 << 31` có dấu gây UB).
3. Mở rộng `g_cmd_table[]` thêm 1 lệnh `cmd_beep(freq_hz)` và gọi qua chỉ số bảng.

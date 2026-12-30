# Mini-Project 01: Telemetry Memory Budget Audit

> Dự án nhỏ cuối **Bài 01 — Mô hình bộ nhớ nhúng**. Mục tiêu là tự tay chẩn đoán, sửa 4 lỗi bộ nhớ thực tế và chứng minh hiệu quả bằng số liệu từ `size -A` và `nm`.

## 🎯 Nhiệm vụ

1. Biên dịch & đo bản gốc [`starter/telemetry_buggy.c`](./starter/telemetry_buggy.c):
   ```powershell
   gcc -Wall -Wextra -O0 -g "-Wl,-Map=buggy.map" starter/telemetry_buggy.c -o buggy.exe
   .\buggy.exe
   size -A buggy.exe
   nm -n buggy.exe | Select-String -Pattern "g_calib_lut|g_tx_scratch"
   ```
2. Copy `starter/telemetry_buggy.c` sang **`src/telemetry_fixed.c`**.
3. Sửa triệt để **4 lỗi bộ nhớ**:
   - **Lỗi 1**: Đưa `g_calib_lut` vào `.rodata` (`.rdata` trên MinGW) bằng `const`.
   - **Lỗi 2**: Đưa `g_tx_scratch` vào `.bss` (không tốn Flash LMA).
   - **Lỗi 3**: Loại bỏ mảng `frame_buf` quá lớn khỏi Stack (chuyển sang cấp phát tĩnh có kiểm soát).
   - **Lỗi 4**: Loại bỏ hoàn toàn `malloc` / `free` trong vòng lặp định kỳ (thay bằng buffer tĩnh).
4. Đo lại `size -A` và `nm` cho `src/telemetry_fixed.c`, điền vào bảng bên dưới rồi commit & push lên repo của bạn!

---

## 📊 Bảng kết quả đo kiểm (Bạn tự điền)

| Chỉ số | Trước (`telemetry_buggy.c`) | Sau (`telemetry_fixed.c`) | Ghi chú |
| --- | --- | --- | --- |
| `.data` (bytes) | `...` | `...` | Giảm được ~3072 B |
| `.rodata` / `.rdata` (bytes) | `...` | `...` | Chứa `g_calib_lut` |
| `.bss` (bytes) | `...` | `...` | Chứa buffer tĩnh |
| Số lần gọi `malloc`/`free` | `3` | `0` | 100% static |
| Stack frame `process_frame()` | `~65536 B` | `< 128 B` | An toàn cho RTOS |

## ✅ Checklist nộp bài

- [ ] `src/telemetry_fixed.c` biên dịch sạch với `-Wall -Wextra` (0 warning).
- [ ] `nm` xác nhận `g_calib_lut` là `R` (`.rodata`/`.rdata`) và `g_tx_scratch` là `B` (`.bss`).
- [ ] Không còn `#include <stdlib.h>` hay `malloc`/`free`.
- [ ] Đã cập nhật bảng số liệu ở trên và `git push` lên GitHub.

# Mini-Project 03: `-O2` ISR Watchdog & Button Debounce Engine

> Kiểm chứng thực tế bản chất `volatile` + `const` bằng cách chạy **luồng nền mô phỏng ISR 1 kHz** (Win32 `CreateThread`) trong khi code của bạn bị ép biên dịch ở **`-O2`** (mức tối ưu mạnh hay làm treo code thiếu `volatile`!).

## 🎯 Nhiệm vụ

Viết **`src/isr_engine.c`** hiện thực 3 hàm trong [`include/isr_engine.h`](./include/isr_engine.h):
1. `isr_wait_ready(const SimulatedHw_t *hw, uint32_t timeout_ms)` — chờ cờ `HW_SR_READY_BIT` bật hoặc thoát an toàn khi quá `timeout_ms`.
2. `isr_wait_debounced_press(const SimulatedHw_t *hw, uint32_t timeout_ms)` — lọc nhiễu dội phím (bỏ qua xung 1 tick lẻ, chỉ trả về `true` khi `btn_raw == 1` trong **3 tick liên tiếp**).
3. `isr_measure_ticks(const SimulatedHw_t *hw, uint32_t target_delta)` — đo khoảng `target_delta` tick an toàn trước hiện tượng wrap-around của `uint32_t`.

## 🧪 Biên dịch & chạy ở `-O2` (PowerShell)

```powershell
cd mini-project/03_isr_watchdog_o2_engine
gcc -std=c11 -Wall -Wextra -Werror -O2 -Iinclude src/isr_engine.c tests/test_mp03.c -o test_mp03.exe
.\test_mp03.exe
```

## ✅ Tiêu chí đạt

- [ ] Vượt qua toàn bộ stress test ở **`-O2`** không bị treo vòng lặp.
- [ ] Không dùng con trỏ ép bỏ `volatile` hay `const`.
- [ ] Kiểm tra wrap-around bằng phép trừ không dấu `(uint32_t)(hw->tick_ms - start) >= target_delta`.

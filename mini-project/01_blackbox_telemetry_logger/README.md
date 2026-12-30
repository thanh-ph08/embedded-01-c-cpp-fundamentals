# Mini-Project 01: Robot / Drone Black-Box Telemetry Logger

> Dự án thực tế mô phỏng mô-đun **Black-Box Flight/Robot Logger** chạy hoàn toàn bằng bộ nhớ tĩnh (0 byte `malloc`), có **script CI kiểm tra ngân sách Flash/SRAM tự động** như trong dự án firmware công nghiệp.

## 🎯 Yêu cầu kỹ thuật

Tự cài đặt file **`src/blackbox.c`** hiện thực toàn bộ API trong [`include/blackbox.h`](./include/blackbox.h):

1. **Bảng tra cứu Sin Q15** (`256` phần tử `int16_t`, biên độ `±32767`): bắt buộc gắn `static const` để nằm ở **`.rodata` / `.rdata`** (`>= 512 B`, tốn 0 B SRAM).
2. **Cấu hình PID mặc định** (`PidConfig_t`, ví dụ `kp = 1.0f, ki = 0.0f, kd = 0.0f`): nằm ở **`.data`** (`<= 64 B`).
3. **Bộ đệm vòng 256 frame `TelemetryFrame_t`**: bắt buộc đặt tĩnh ở **`.bss`** (`0 B Flash`, ghi đè frame cũ nhất khi đầy).
4. **Tuyệt đối không dùng** `malloc`, `calloc`, `realloc`, `free`.
5. **Không dùng mảng lớn trên Stack**.

## 🧪 Chạy kiểm thử & CI Memory Budget Gate (PowerShell)

```powershell
cd mini-project/01_blackbox_telemetry_logger
.\tests\check_budget.ps1
```

Script sẽ tự động:
- Biên dịch `src/blackbox.c` với `-std=c11 -Wall -Wextra -Werror -Os`.
- Quét symbol `nm -u` chặn mọi hàm cấp phát động.
- Đo `size -A blackbox.o` đảm bảo `.data <= 64 B`, `.rodata/.rdata >= 512 B`, `.bss >= 3072 B`.
- Chạy unit test ghi 300 frame (wrap-around), kiểm tra Q15 sin LUT & cấu hình PID.

## 🔌 Đem sang STM32 / ESP32

Module `blackbox.h` / `blackbox.c` không phụ thuộc thư viện PC — bạn có thể copy thẳng vào project **STM32F411** (ghi mỗi vòng lặp 500 Hz) hoặc **ESP32-S3** và xả toàn bộ 256 frame qua UART/DMA khi robot gặp sự cố!

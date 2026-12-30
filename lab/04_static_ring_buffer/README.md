# Lab 04: Static Ring Buffer (SPSC, Power-of-2)

- Bài học HTML (VI ⇄ EN): https://thanh-ph08.github.io/embedded-01-c-cpp-fundamentals/04-static-allocation.html

## Chạy nhanh (Windows PowerShell)

```powershell
gcc -std=c11 -Wall -Wextra -O2 ringbuf_lab.c -o ringbuf_lab.exe
.\ringbuf_lab.exe
```

## Thí nghiệm

1. Quan sát cách `head & (RB_CAPACITY - 1u)` thay thế phép chia dư `%` chậm chạp trên MCU.
2. Thử đổi `head` và `tail` khởi tạo về `0xFFFFFFFDu` để kiểm chứng phép trừ không dấu `(uint32_t)(head - tail)` vẫn đúng khi tràn số 32-bit!

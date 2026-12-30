# Lab 01: Mô hình bộ nhớ nhúng (Memory Map Lab)

Thực hành kiểm chứng 6 phân vùng bộ nhớ (`.text`, `.rodata`/`.rdata`, `.data`, `.bss`, `Heap`, `Stack`) trên PC bằng `gcc`, `size`, `nm` và file `.map`.

- Bài học HTML tương tác (VI ⇄ EN): https://thanh-ph08.github.io/embedded-01-c-cpp-fundamentals/01-memory-model.html

---

## 1. Biên dịch & kiểm tra (Windows PowerShell)

```powershell
# Biên dịch kèm debug symbol (-g), tắt tối ưu (-O0) và xuất file .map
gcc -Wall -Wextra -O0 -g "-Wl,-Map=memory_lab.map" memory_lab.c -o memory_lab.exe

# Chạy để quan sát địa chỉ runtime
.\memory_lab.exe

# Xem tổng kích thước từng vùng (.text, .data, .bss)
size memory_lab.exe

# Xem chi tiết từng section (Windows MinGW hiển thị .rodata là .rdata)
size -A memory_lab.exe

# Xem địa chỉ & ký hiệu phân vùng từng biến/hàm
nm -n memory_lab.exe | Select-String -Pattern "g_sin_lut|g_firmware_name|g_boot_counter|g_sensor_buffer|g_error_count|s_call_count|s_magic|inspect_stack_frame"
```

## 2. Ba thí nghiệm bắt buộc

1. **Thí nghiệm 1 — Quên `const`**: Tăng `g_sin_lut` lên `1024` byte, đo `size -A` khi **có** `const` và khi **bỏ** `const`. Ghi nhận sự thay đổi của `.rdata` và `.data`.
2. **Thí nghiệm 2 — Khởi tạo `= 0`**: Đổi `g_boot_counter = 42;` thành `g_boot_counter = 0;`. Chạy `nm` để thấy ký hiệu đổi từ `D` (`.data`) sang `B` (`.bss`).
3. **Thí nghiệm 3 — Gây Stack Overflow**: Tăng `local_arr[64]` lên `2 * 1024 * 1024` byte, chạy để quan sát crash; sau đó thêm `static` để chuyển sang `.bss` và chạy lại bình thường.

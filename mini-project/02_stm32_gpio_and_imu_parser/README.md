# Mini-Project 02: STM32F411 GPIO Register Driver & IMU Frame Parser

> Hai module C11 dùng thẳng được lên **STM32F411** thật ở Chương 02:
> 1. **`src/stm32f411_gpio.c`**: Driver thao tác trực tiếp thanh ghi `MODER`, `AFR[0..1]`, `BSRR` (atomic), `ODR`, `IDR` đúng bản đồ RM0383.
> 2. **`src/imu_frame.c`**: Parser giải mã burst 14 byte **Big-Endian `int16_t`** của MPU6050/IMU kèm kiểm tra **CRC-8 (poly `0x07`)**.

## 🧪 Biên dịch & kiểm thử (Windows PowerShell)

```powershell
cd mini-project/02_stm32_gpio_and_imu_parser
gcc -std=c11 -Wall -Wextra -Werror -Iinclude src/stm32f411_gpio.c src/imu_frame.c tests/test_mp02.c -o test_mp02.exe
.\test_mp02.exe
```

## ✅ Tiêu chí đạt

- [ ] `gpio_set_mode` và `gpio_set_alt_func` xóa đúng mặt nạ bit (2-bit / 4-bit) mà không làm hỏng pin lân cận.
- [ ] `gpio_write_pin` ghi atomic qua `BSRR` (lower 16 bit SET, upper 16 bit RESET).
- [ ] `imu_parse_frame` giải mã đúng số âm bù 2 (`-1000`, `-32768`) và loại bỏ frame sai header/CRC-8.
- [ ] Đã đẩy `src/stm32f411_gpio.c` và `src/imu_frame.c` lên GitHub.

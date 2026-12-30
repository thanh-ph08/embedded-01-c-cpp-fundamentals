# Chapter 01 — C/C++ for Embedded Systems (`thanh-ph08`)

> Chương 1 hoàn chỉnh (**4 / 4 LIVE**) của lộ trình **01. Lập trình Nhúng & RTOS** — gồm giáo trình HTML tương tác chuyên sâu (**Từ lớn → Nhỏ**, song ngữ **VI ⇄ EN**), 4 Lab thực hành trên PC (`gcc`, `size`, `nm`, `objdump`), và **4 Mini-Project thực tế** kèm unit test & CI Gate.

- 🌐 **Hub tổng hợp**: https://thanh-ph08.github.io/embedded-rtos-hub/
- 📘 **Mục lục Chương 01 (HTML VI ⇄ EN)**: https://thanh-ph08.github.io/embedded-01-c-cpp-fundamentals/

## 📚 Danh sách 4 bài học, Lab & Mini-Project thực tế

| Bài | Chủ đề | HTML (VI ⇄ EN) | Lab | Mini-Project thực tế |
| --- | --- | --- | --- | --- |
| **01** | Mô hình bộ nhớ nhúng | [01-memory-model.html](https://thanh-ph08.github.io/embedded-01-c-cpp-fundamentals/01-memory-model.html) | [`lab/01_memory_model`](./lab/01_memory_model/) | [`01_blackbox_telemetry_logger`](./mini-project/01_blackbox_telemetry_logger/) *(CI Memory Budget Gate)* |
| **02** | Quản lý con trỏ và thao tác bit | [02-pointers-bitops.html](https://thanh-ph08.github.io/embedded-01-c-cpp-fundamentals/02-pointers-bitops.html) | [`lab/02_pointers_bitops`](./lab/02_pointers_bitops/) | [`02_stm32_gpio_and_imu_parser`](./mini-project/02_stm32_gpio_and_imu_parser/) *(RM0383 GPIO + IMU CRC-8)* |
| **03** | Từ khóa `volatile` và `const` | [03-volatile-const.html](https://thanh-ph08.github.io/embedded-01-c-cpp-fundamentals/03-volatile-const.html) | [`lab/03_volatile_const`](./lab/03_volatile_const/) | [`03_isr_watchdog_o2_engine`](./mini-project/03_isr_watchdog_o2_engine/) *(Multi-threaded `-O2` ISR Test)* |
| **04** | Cấp phát tĩnh thay cho `malloc`/`new` | [04-static-allocation.html](https://thanh-ph08.github.io/embedded-01-c-cpp-fundamentals/04-static-allocation.html) | [`lab/04_static_ring_buffer`](./lab/04_static_ring_buffer/) | [`04_production_ringbuf_and_pool`](./mini-project/04_production_ringbuf_and_pool/) *(1M-byte + 100k Stress + Zero-Malloc Gate)* |

## 📖 Official Reference Manuals

- [ST STM32F411 Reference Manual (RM0383)](https://www.st.com/resource/en/reference_manual/rm0383-stm32f411xce-advanced-armbased-32bit-mcus-stmicroelectronics.pdf)
- [Espressif ESP-IDF — ESP32-S3 Memory Types](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-guides/memory-types.html)
- [ARM Cortex-M4 Devices Generic User Guide (DUI0553)](https://developer.arm.com/docs/dui0553/b)

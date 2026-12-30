# Chapter 01 — C/C++ for Embedded Systems (`thanh-ph08`)

> Chương 1 của lộ trình **01. Lập trình Nhúng & RTOS** — kết hợp **tài liệu HTML tương tác song ngữ VI ⇄ EN**, **Lab thực hành trên PC (`gcc`, `size`, `nm`)** và **không gian nộp Mini-Project** của chính bạn.

- 🌐 **Hub tổng hợp**: https://thanh-ph08.github.io/embedded-rtos-hub/
- 📘 **Trang Chương 01 (HTML VI ⇄ EN)**: https://thanh-ph08.github.io/embedded-01-c-cpp-fundamentals/
- 🧠 **Bài 01 — Mô hình bộ nhớ nhúng (LIVE)**: https://thanh-ph08.github.io/embedded-01-c-cpp-fundamentals/01-memory-model.html

---

## 📁 Cấu trúc repository

```text
embedded-01-c-cpp-fundamentals/
├── docs/                                # Web HTML tương tác song ngữ VI ⇄ EN (GitHub Pages)
│   ├── index.html                       # Mục lục Chương 01
│   └── 01-memory-model.html             # Bài 01 (Interactive Prototype)
├── lab/                                 # Lab thực hành do mình chạy để hiểu nguyên lý
│   └── 01_memory_model/
│       ├── memory_lab.c
│       └── README.md
└── mini-project/                        # Không gian tự code dự án nhỏ & push lên GitHub
    └── 01_memory_budget_audit/
        ├── starter/telemetry_buggy.c
        ├── src/                         # Đặt code bài giải của bạn (telemetry_fixed.c)
        └── README.md
```

## 📚 Danh sách bài học

| Bài | Chủ đề | HTML (VI ⇄ EN) | Lab | Mini-Project | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| **01** | Mô hình bộ nhớ nhúng | [01-memory-model.html](https://thanh-ph08.github.io/embedded-01-c-cpp-fundamentals/01-memory-model.html) | [`lab/01_memory_model`](./lab/01_memory_model/) | [`mini-project/01_memory_budget_audit`](./mini-project/01_memory_budget_audit/) | 🟢 LIVE |
| **02** | Quản lý con trỏ và thao tác bit | *(Chờ duyệt mẫu)* | `lab/02_pointers_bitops` | `mini-project/02_reg_bitfield_lab` | ⏳ Planned |
| **03** | Từ khóa `volatile` và `const` | *(Chờ duyệt mẫu)* | `lab/03_volatile_const` | `mini-project/03_optimizer_trap` | ⏳ Planned |
| **04** | Cấp phát tĩnh thay cho `malloc`/`new` | *(Chờ duyệt mẫu)* | `lab/04_static_ring_buffer` | `mini-project/04_static_ring_buffer_pkg` | ⏳ Planned |

## 📖 Official Reference Manuals

- [ST STM32F411 Reference Manual (RM0383)](https://www.st.com/resource/en/reference_manual/rm0383-stm32f411xce-advanced-armbased-32bit-mcus-stmicroelectronics.pdf)
- [Espressif ESP-IDF — ESP32-S3 Memory Types](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-guides/memory-types.html)
- [ARM Cortex-M4 Devices Generic User Guide (DUI0553)](https://developer.arm.com/docs/dui0553/b)

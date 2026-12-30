# Mini-Project 04: Production Static Ring Buffer & O(1) Memory Pool

> Hai thư viện C11 **tái sử dụng thẳng cho Chương 02 (UART DMA + IDLE-Line) và Capstone**:
> 1. **`src/ringbuf.c`** ([`include/ringbuf.h`](./include/ringbuf.h)): Lock-free SPSC Static Ring Buffer (lũy thừa của 2).
> 2. **`src/mempool.c`** ([`include/mempool.h`](./include/mempool.h)): Fixed-Block Memory Pool O(1) intrusive free-list (0 phân mảnh).

## 🧪 Chạy stress test 1 triệu byte & Zero-Malloc CI Gate (PowerShell)

```powershell
cd mini-project/04_production_ringbuf_and_pool
.\tests\check_no_malloc.ps1
```

Script tự động biên dịch với `-O2 -Wall -Wextra -Werror`, quét `nm -u` đảm bảo **0 ký hiệu `malloc/calloc/realloc/free`**, rồi chạy test **1.000.000 byte streaming** cho Ring Buffer và **100.000 chu kỳ alloc/free ngẫu nhiên** cho Memory Pool.

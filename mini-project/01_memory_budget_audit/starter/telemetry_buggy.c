#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * ============================================================================
 * MINI-PROJECT 01 (STARTER): TELEMETRY MEMORY BUDGET AUDIT
 * ============================================================================
 * File này đang chứa 4 lỗi thiết kế bộ nhớ nhúng kinh điển.
 * Nhiệm vụ của bạn:
 *   1. Biên dịch & đo baseline bằng `size -A` và `nm`.
 *   2. Copy file này sang `../src/telemetry_fixed.c`.
 *   3. Sửa sạch cả 4 lỗi để tối ưu Flash/SRAM và loại bỏ hoàn toàn `malloc`!
 *   4. Đo lại `size -A` + `nm`, ghi bảng Trước/Sau vào README.md rồi git push.
 */

/* Đặt = 1 để tự mắt chứng kiến Stack Overflow khi chạy */
#define TRIGGER_STACK_OVERFLOW 0

/* [LỖI 1] Bảng tra cứu 2048 byte KHÔNG có `const` -> chui vào .data (tốn cả Flash & SRAM!) */
uint8_t g_calib_lut[2048] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15
};

/* [LỖI 2] Bộ đệm nháp 1024 byte khởi tạo phần tử khác 0 không cần thiết -> phình .data thay vì .bss */
uint8_t g_tx_scratch[1024] = { 1 };

static void process_frame(uint32_t seq)
{
#if TRIGGER_STACK_OVERFLOW
    /* [LỖI 3] Mảng cục bộ khổng lồ trên Stack -> Stack Overflow! */
    uint8_t frame_buf[2 * 1024 * 1024];
#else
    /* [LỖI 3] Mảng cục bộ 64 KB trên Stack -> quá lớn cho Task RTOS (thường chỉ 2-8 KB)! */
    uint8_t frame_buf[65536];
#endif
    frame_buf[0] = (uint8_t)(seq & 0xFFu);
    frame_buf[1] = g_calib_lut[seq % 16u];
    g_tx_scratch[0] = (uint8_t)(frame_buf[0] ^ frame_buf[1]);

    printf("[seq=%u] frame_buf(Stack)=%p (%zu B) | g_tx_scratch[0]=%u\n",
           (unsigned)seq,
           (void *)frame_buf,
           sizeof(frame_buf),
           (unsigned)g_tx_scratch[0]);
}

int main(void)
{
    printf("=== MINI-PROJECT 01 STARTER: MEMORY AUDIT (BUGGY) ===\n");
    printf("g_calib_lut  : %p (%zu B) - kiem tra co nam o .data khong!\n",
           (void *)g_calib_lut, sizeof(g_calib_lut));
    printf("g_tx_scratch : %p (%zu B) - kiem tra co nam o .data khong!\n",
           (void *)g_tx_scratch, sizeof(g_tx_scratch));

    for (uint32_t i = 0; i < 3; i++) {
        /* [LỖI 4] Gọi malloc/free lặp đi lặp lại trong vòng lặp định kỳ -> nguy cơ phân mảnh Heap! */
        uint8_t *packet = (uint8_t *)malloc(256);
        if (packet == NULL) {
            return 1;
        }
        memset(packet, (int)i, 256);
        process_frame(i + packet[0]);
        free(packet);
    }

    printf("Hoan thanh baseline. Hay copy sang ../src/telemetry_fixed.c va sua 4 loi!\n");
    return 0;
}

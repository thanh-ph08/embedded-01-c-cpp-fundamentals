#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/*
 * ============================================================================
 * LAB 04: STATIC SPSC RING BUFFER (LŨY THỪA CỦA 2, 0 BYTE MALLOC)
 * ============================================================================
 * Mô hình Producer (ISR/DMA) -> Consumer (Main/Task) dùng chỉ số unsigned
 * chạy tự do (free-running) + mặt nạ bit `& (SIZE - 1)` cực nhanh trên MCU!
 */

#define RB_CAPACITY 8u
_Static_assert((RB_CAPACITY & (RB_CAPACITY - 1u)) == 0u, "Capacity must be power of 2");

typedef struct {
    uint8_t           buf[RB_CAPACITY];
    volatile uint32_t head; /* Chỉ Producer (ISR/DMA) ghi */
    volatile uint32_t tail; /* Chỉ Consumer (Main/Task) ghi */
} StaticRb_t;

static StaticRb_t g_uart_rx_rb = {0};

static inline uint32_t rb_count(const StaticRb_t *rb)
{
    return (uint32_t)(rb->head - rb->tail);
}

static inline bool rb_push(StaticRb_t *rb, uint8_t byte)
{
    if (rb_count(rb) >= RB_CAPACITY) {
        return false; /* Đầy */
    }
    rb->buf[rb->head & (RB_CAPACITY - 1u)] = byte;
    rb->head++;
    return true;
}

static inline bool rb_pop(StaticRb_t *rb, uint8_t *out)
{
    if (rb->head == rb->tail) {
        return false; /* Rỗng */
    }
    *out = rb->buf[rb->tail & (RB_CAPACITY - 1u)];
    rb->tail++;
    return true;
}

int main(void)
{
    printf("=== LAB 04: STATIC POWER-OF-2 SPSC RING BUFFER ===\n");

    /* Push 10 bytes vào buffer 8 ô -> 8 OK, 2 bị từ chối an toàn */
    uint32_t pushed = 0;
    for (uint8_t i = 0; i < 10u; i++) {
        if (rb_push(&g_uart_rx_rb, (uint8_t)(0xA0u + i))) {
            pushed++;
        }
    }
    printf("Push 10 -> accepted=%u, head=%u, tail=%u, count=%u\n",
           (unsigned)pushed, (unsigned)g_uart_rx_rb.head,
           (unsigned)g_uart_rx_rb.tail, (unsigned)rb_count(&g_uart_rx_rb));

    /* Pop 4 bytes rồi push thêm 4 bytes để kiểm chứng wrap-around */
    uint8_t v = 0;
    for (int i = 0; i < 4; i++) {
        if (rb_pop(&g_uart_rx_rb, &v)) {
            printf("  pop -> 0x%02X\n", v);
        }
    }
    for (uint8_t i = 0; i < 4u; i++) {
        (void)rb_push(&g_uart_rx_rb, (uint8_t)(0xB0u + i));
    }

    printf("After wrap-around: head=%u, tail=%u, count=%u\n",
           (unsigned)g_uart_rx_rb.head, (unsigned)g_uart_rx_rb.tail,
           (unsigned)rb_count(&g_uart_rx_rb));

    while (rb_pop(&g_uart_rx_rb, &v)) {
        printf("  drain -> 0x%02X\n", v);
    }

    /* Stress test: mô phỏng 100000 byte truyền liên tục qua buffer 8 ô */
    uint32_t rx_ok = 0;
    for (uint32_t i = 0; i < 100000u; i++) {
        uint8_t tx = (uint8_t)(i & 0xFFu);
        uint8_t rx = 0;
        if (rb_push(&g_uart_rx_rb, tx) && rb_pop(&g_uart_rx_rb, &rx) && rx == tx) {
            rx_ok++;
        }
    }
    printf("Stress test: %u / 100000 bytes matched (0 byte malloc!)\n", (unsigned)rx_ok);
    return 0;
}

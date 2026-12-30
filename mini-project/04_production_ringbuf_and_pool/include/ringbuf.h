#ifndef RINGBUF_H
#define RINGBUF_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * ============================================================================
 * PRODUCTION STATIC SPSC RING BUFFER (0 BYTE MALLOC)
 * ============================================================================
 * Tái sử dụng trực tiếp ở Chương 02 (UART DMA + IDLE-Line) và Capstone!
 * Ràng buộc: `capacity` BẮT BUỘC là lũy thừa của 2 (vd 16, 64, 256, 1024).
 */

typedef struct {
    uint8_t          *storage;  /* Con trỏ tới mảng tĩnh ở .bss */
    size_t            mask;     /* = capacity - 1 */
    volatile uint32_t head;     /* Chỉ Producer ghi */
    volatile uint32_t tail;     /* Chỉ Consumer ghi */
} RingBuf_t;

bool   rb_init(RingBuf_t *rb, uint8_t *storage, size_t capacity);
size_t rb_count(const RingBuf_t *rb);
size_t rb_free_space(const RingBuf_t *rb);
bool   rb_push(RingBuf_t *rb, uint8_t byte);
bool   rb_pop(RingBuf_t *rb, uint8_t *out_byte);
size_t rb_write(RingBuf_t *rb, const uint8_t *data, size_t len);
size_t rb_read(RingBuf_t *rb, uint8_t *out_data, size_t len);
bool   rb_peek(const RingBuf_t *rb, size_t offset, uint8_t *out_byte);

#endif /* RINGBUF_H */

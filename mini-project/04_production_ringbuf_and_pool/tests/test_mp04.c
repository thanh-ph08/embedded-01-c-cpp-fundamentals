#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "ringbuf.h"
#include "mempool.h"

#define RB_SZ        64u
#define POOL_BLK_SZ  64u
#define POOL_BLK_CNT 16u

static uint8_t s_rb_mem[RB_SZ];
static _Alignas(void *) uint8_t s_pool_mem[POOL_BLK_SZ * POOL_BLK_CNT];

static uint32_t xorshift32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

int main(void)
{
    printf("=== TEST MINI-PROJECT 04: PRODUCTION RINGBUF & O(1) MEMPOOL ===\n");

    /* 1. Reject non-power-of-2 capacity */
    RingBuf_t rb = {0};
    assert(rb_init(&rb, s_rb_mem, 50u) == false);
    assert(rb_init(&rb, s_rb_mem, RB_SZ) == true);
    assert(rb_count(&rb) == 0u);
    assert(rb_free_space(&rb) == RB_SZ);

    /* 2. Fill, overflow check, peek, and drain */
    for (uint8_t i = 0; i < RB_SZ; i++) {
        assert(rb_push(&rb, i) == true);
    }
    assert(rb_push(&rb, 0xFFu) == false);
    assert(rb_free_space(&rb) == 0u);

    uint8_t pk = 0;
    assert(rb_peek(&rb, 0u, &pk) && pk == 0u);
    assert(rb_peek(&rb, 10u, &pk) && pk == 10u);
    assert(rb_peek(&rb, RB_SZ, &pk) == false);

    uint8_t tmp[RB_SZ];
    assert(rb_read(&rb, tmp, RB_SZ) == RB_SZ);
    for (uint8_t i = 0; i < RB_SZ; i++) assert(tmp[i] == i);

    /* 3. 1,000,000-byte streaming integrity test (random burst sizes) */
    uint32_t rng = 0x12345678u;
    uint32_t tx_seq = 0, rx_seq = 0;
    while (rx_seq < 1000000u) {
        size_t chunk = (xorshift32(&rng) % 23u) + 1u;
        uint8_t tx_buf[24], rx_buf[24];
        size_t to_send = chunk;
        if (tx_seq + to_send > 1000000u) to_send = 1000000u - tx_seq;
        for (size_t i = 0; i < to_send; i++) tx_buf[i] = (uint8_t)((tx_seq + i) & 0xFFu);
        size_t w = rb_write(&rb, tx_buf, to_send);
        tx_seq += (uint32_t)w;

        size_t to_read = (xorshift32(&rng) % 19u) + 1u;
        size_t r = rb_read(&rb, rx_buf, to_read);
        for (size_t i = 0; i < r; i++) {
            assert(rx_buf[i] == (uint8_t)((rx_seq + i) & 0xFFu));
        }
        rx_seq += (uint32_t)r;
    }
    printf("  [OK] RingBuf 1,000,000-byte streaming integrity PASSED!\n");

    /* 4. MemPool O(1) alloc/free & 100,000 randomized stress cycles */
    MemPool_t pool = {0};
    assert(pool_init(&pool, s_pool_mem, POOL_BLK_SZ, POOL_BLK_CNT) == true);
    assert(pool_available(&pool) == POOL_BLK_CNT);

    void *ptrs[POOL_BLK_CNT] = {0};
    for (int i = 0; i < (int)POOL_BLK_CNT; i++) {
        ptrs[i] = pool_alloc(&pool);
        assert(ptrs[i] != NULL);
        memset(ptrs[i], i, POOL_BLK_SZ);
    }
    assert(pool_alloc(&pool) == NULL); /* Exhausted */
    assert(pool_available(&pool) == 0u);

    /* Free out-of-range pointer must fail safely */
    uint8_t foreign = 0;
    assert(pool_free(&pool, &foreign) == false);

    for (uint32_t iter = 0; iter < 100000u; iter++) {
        uint32_t idx = xorshift32(&rng) % POOL_BLK_CNT;
        if (ptrs[idx] != NULL) {
            assert(pool_free(&pool, ptrs[idx]) == true);
            ptrs[idx] = NULL;
        } else {
            ptrs[idx] = pool_alloc(&pool);
            assert(ptrs[idx] != NULL);
            memset(ptrs[idx], (int)(idx & 0xFFu), POOL_BLK_SZ);
        }
    }
    for (int i = 0; i < (int)POOL_BLK_CNT; i++) {
        if (ptrs[i] != NULL) assert(pool_free(&pool, ptrs[i]) == true);
    }
    assert(pool_available(&pool) == POOL_BLK_CNT);
    printf("  [OK] MemPool 100,000 random alloc/free cycles PASSED (0 fragmentation)!\n");
    return 0;
}

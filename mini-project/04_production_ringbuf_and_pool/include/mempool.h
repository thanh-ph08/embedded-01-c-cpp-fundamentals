#ifndef MEMPOOL_H
#define MEMPOOL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * ============================================================================
 * O(1) FIXED-BLOCK STATIC MEMORY POOL (0 FRAGMENTATION, 0 MALLOC)
 * ============================================================================
 * Dùng cấp phát gói tin / frame cố định kích thước trong hệ thống thời gian thực
 * với độ trễ O(1) xác định và KHÔNG bao giờ bị phân mảnh Heap.
 *
 * Ràng buộc: `block_size >= sizeof(void *)` và bộ đệm `storage` được căn chỉnh
 * tối thiểu theo alignof(void *).
 */

typedef struct {
    uint8_t *storage;
    void    *free_list;
    size_t   block_size;
    size_t   block_count;
    size_t   free_count;
} MemPool_t;

bool   pool_init(MemPool_t *pool, uint8_t *storage, size_t block_size, size_t block_count);
void  *pool_alloc(MemPool_t *pool);
bool   pool_free(MemPool_t *pool, void *ptr);
size_t pool_available(const MemPool_t *pool);

#endif /* MEMPOOL_H */

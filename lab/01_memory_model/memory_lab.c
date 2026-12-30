#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * ============================================================================
 * LAB 01: MÔ HÌNH BỘ NHỚ NHÚNG (EMBEDDED MEMORY MODEL)
 * ============================================================================
 * Mục tiêu:
 *   1. Quan sát vị trí thực tế của 6 phân vùng:
 *      .text, .rodata (.rdata trên Windows MinGW), .data, .bss, Heap, Stack.
 *   2. Chứng minh Stack tăng từ địa chỉ CAO -> THẤP qua đệ quy.
 *   3. Đối chiếu địa chỉ runtime với kết quả từ lệnh `size`, `nm` và file `.map`.
 */

/* --- 1. Phân vùng .rodata (.rdata trên MinGW) -> Trên MCU nằm ở FLASH --- */
const uint8_t g_sin_lut[16] = {
    128, 176, 218, 245, 255, 245, 218, 176,
    128,  79,  37,  10,   0,  10,  37,  79
};
const char g_firmware_name[] = "Embedded-RTOS-Lab-01";

/* --- 2. Phân vùng .data -> Khởi tạo KHÁC 0 (Trên MCU: LMA Flash, VMA SRAM) --- */
uint32_t g_boot_counter = 42;

/* --- 3. Phân vùng .bss -> Chưa khởi tạo hoặc = 0 (Trên MCU: chỉ tốn SRAM) --- */
uint8_t g_sensor_buffer[256];
uint32_t g_error_count = 0;

/* --- 4. Phân vùng .text -> Mã máy thực thi --- */
static void inspect_stack_frame(int depth)
{
    /* Biến static TRONG hàm KHÔNG nằm trên Stack! */
    static uint32_t s_call_count = 0;          /* Nằm ở .bss */
    static uint32_t s_magic = 0xCAFEBABE;      /* Nằm ở .data */

    /* Biến cục bộ thông thường -> Nằm trên STACK */
    uint8_t local_arr[64];
    local_arr[0] = (uint8_t)depth;

    s_call_count++;

    printf("  [depth=%d] local_arr (Stack) = %p | s_call_count=%u (.bss=%p) | s_magic=0x%X (.data=%p)\n",
           depth,
           (void *)local_arr,
           (unsigned)s_call_count,
           (void *)&s_call_count,
           (unsigned)s_magic,
           (void *)&s_magic);

    if (depth < 3) {
        inspect_stack_frame(depth + 1);
    }

    (void)local_arr[0];
}

int main(void)
{
    /* Chỉ cấp phát 1 lần để minh họa địa chỉ vùng Heap trên sơ đồ bộ nhớ */
    uint8_t *heap_block = (uint8_t *)malloc(128);
    if (heap_block == NULL) {
        fprintf(stderr, "Cap phat Heap that bai!\n");
        return 1;
    }
    heap_block[0] = g_sin_lut[0];

    printf("============================================================\n");
    printf("   LAB 01: BAN DO BO NHO RUNTIME (%s)\n", g_firmware_name);
    printf("============================================================\n");

    printf("[.text]   Dia chi ham main()             : %p\n", (void *)&main);
    printf("[.text]   Dia chi ham inspect_stack()    : %p\n", (void *)&inspect_stack_frame);
    printf("[.rodata] g_sin_lut (const, 16B)         : %p\n", (void *)g_sin_lut);
    printf("[.rodata] g_firmware_name (const char[]) : %p\n", (void *)g_firmware_name);
    printf("[.data]   g_boot_counter (= %u)          : %p\n", (unsigned)g_boot_counter, (void *)&g_boot_counter);
    printf("[.bss]    g_sensor_buffer (256B)         : %p\n", (void *)g_sensor_buffer);
    printf("[.bss]    g_error_count (= %u)            : %p\n", (unsigned)g_error_count, (void *)&g_error_count);
    printf("[Heap]    heap_block (malloc 128B)       : %p\n", (void *)heap_block);

    printf("\n--- Kiem chung chieu tang cua Stack (CAO -> THAP) ---\n");
    inspect_stack_frame(1);

    free(heap_block);
    return 0;
}

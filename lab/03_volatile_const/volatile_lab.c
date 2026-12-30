#include <stdint.h>
#include <stdio.h>

/*
 * ============================================================================
 * LAB 03: TỪ KHÓA volatile VÀ const DUỚI TRÌNH BIÊN DỊCH -O0 VS -O2
 * ============================================================================
 * Mục tiêu: Biên dịch ở -O0 và -O2 rồi dùng `objdump -d` soi tận mắt sự khác biệt
 * giữa vòng lặp chờ KHÔNG có volatile (bị tối ưu thành lặp vô tận!) và CÓ volatile.
 */

uint32_t g_broken_flag = 0;
volatile uint32_t g_safe_flag = 0;

/* Compiler ở -O2 đọc g_broken_flag ĐÚNG 1 LẦN rồi lặp vô tận trong thanh ghi! */
__attribute__((noinline))
void wait_flag_broken(void)
{
    while (g_broken_flag == 0u) {
        /* busy wait */
    }
}

/* Với volatile: compiler BẮT BUỘC đọc lại RAM/thanh ghi ở MỖI vòng lặp */
__attribute__((noinline))
void wait_flag_safe(void)
{
    while (g_safe_flag == 0u) {
        /* busy wait */
    }
}

/* Pointer Qualifier Matrix: con trỏ hằng tới thanh ghi chỉ-đọc thay đổi bởi phần cứng */
static uint32_t g_fake_idr = 0x00002000u;

static uint32_t read_hw_idr(void)
{
    const volatile uint32_t * const p_idr = &g_fake_idr;
    return *p_idr;
}

int main(void)
{
    printf("=== LAB 03: VOLATILE & CONST COMPILER INSPECTION ===\n");
    g_broken_flag = 1u;
    g_safe_flag   = 1u;

    wait_flag_broken();
    wait_flag_safe();

    printf("read_hw_idr() = 0x%08X\n", (unsigned)read_hw_idr());
    printf("Hay chay: gcc -O2 -c volatile_lab.c ; objdump -d volatile_lab.o\n");
    printf("De soi ma assembly cua wait_flag_broken vs wait_flag_safe!\n");
    return 0;
}

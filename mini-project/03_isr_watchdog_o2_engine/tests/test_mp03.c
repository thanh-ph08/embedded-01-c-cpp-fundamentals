#include <assert.h>
#include <stdio.h>
#include <windows.h>
#include "isr_engine.h"

static SimulatedHw_t g_hw = {0};
static volatile LONG g_stop = 0;

/* Luồng nền mô phỏng Timer ISR 1 kHz + nút nhấn có dội phím (bounce) */
static DWORD WINAPI simulated_isr_thread(LPVOID arg)
{
    (void)arg;
    while (InterlockedCompareExchange(&g_stop, 0, 0) == 0) {
        Sleep(2);
        g_hw.tick_ms++;

        if (g_hw.tick_ms == 15u) {
            g_hw.status_reg |= HW_SR_READY_BIT;
        }
        /* Giả lập dội phím ở tick 20, 22 rồi nhấn ổn định từ tick 26..40 */
        if (g_hw.tick_ms == 20u || g_hw.tick_ms == 22u) {
            g_hw.btn_raw = 1u;
        } else if (g_hw.tick_ms == 21u || g_hw.tick_ms == 23u) {
            g_hw.btn_raw = 0u;
        } else if (g_hw.tick_ms >= 26u && g_hw.tick_ms <= 40u) {
            g_hw.btn_raw = 1u;
        } else {
            g_hw.btn_raw = 0u;
        }
    }
    return 0;
}

int main(void)
{
    printf("=== TEST MINI-PROJECT 03: -O2 ISR / DEBOUNCE / WATCHDOG ===\n");
    HANDLE th = CreateThread(NULL, 0, simulated_isr_thread, NULL, 0, NULL);
    assert(th != NULL);

    /* 1. Chờ cờ READY từ ISR dưới -O2 (timeout = 100 ms) */
    bool ready = isr_wait_ready(&g_hw, 100u);
    assert(ready == true);
    printf("  [OK] Ready flag caught at tick_ms=%u\n", (unsigned)g_hw.tick_ms);

    /* 2. Bỏ qua dội phím 1 tick, chỉ bắt khi nhấn ổn định >= 3 tick */
    bool pressed = isr_wait_debounced_press(&g_hw, 120u);
    assert(pressed == true);
    assert(g_hw.tick_ms >= 28u);
    printf("  [OK] Debounced button press caught at tick_ms=%u\n", (unsigned)g_hw.tick_ms);

    /* 3. Đo delta 5 tick từ SysTick */
    uint32_t delta = isr_measure_ticks(&g_hw, 5u);
    assert(delta >= 5u);
    printf("  [OK] Measured SysTick delta=%u\n", (unsigned)delta);

    /* 4. Test timeout khi bit không bao giờ bật (dùng hw khác) */
    SimulatedHw_t dead_hw = {0};
    assert(isr_wait_ready(&dead_hw, 0u) == false);

    InterlockedExchange(&g_stop, 1);
    WaitForSingleObject(th, INFINITE);
    CloseHandle(th);
    printf("ALL MP03 (-O2) TESTS PASSED!\n");
    return 0;
}

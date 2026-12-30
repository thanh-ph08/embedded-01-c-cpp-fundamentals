#ifndef ISR_ENGINE_H
#define ISR_ENGINE_H

#include <stdbool.h>
#include <stdint.h>

/*
 * ============================================================================
 * MINI-PROJECT 03: MULTI-THREADED -O2 ISR / DEBOUNCE / WATCHDOG ENGINE
 * ============================================================================
 * Mô phỏng 1 luồng ISR nền chạy bất đồng bộ ở tần số cao (Win32 CreateThread)
 * cập nhật các thanh ghi phần cứng giả lập `SimulatedHw_t`.
 *
 * Chương trình test ĐƯỢC BIÊN DỊCH Ở `-O2`!
 * Nếu bạn quên `volatile` ở các cờ/thanh ghi dùng chung với ISR -> treo vô tận!
 */

#define HW_SR_TICK_BIT   (1u << 0)
#define HW_SR_BTN_BIT    (1u << 1)
#define HW_SR_READY_BIT  (1u << 2)

typedef struct {
    volatile uint32_t status_reg;   /* Thanh ghi trạng thái cập nhật bởi ISR */
    volatile uint32_t tick_ms;      /* Bộ đếm millisecond cập nhật bởi SysTick ISR */
    volatile uint32_t btn_raw;      /* Trạng thái nút nhấn thô (có nhiễu dội!) */
} SimulatedHw_t;

/* Cài đặt các hàm sau trong src/isr_engine.c */
/* Chờ tới khi (hw->status_reg & HW_SR_READY_BIT) != 0 hoặc hết timeout_ms */
bool isr_wait_ready(const SimulatedHw_t *hw, uint32_t timeout_ms);

/* Đọc debounced button: trả về true khi thấy nút nhấn ổn định >= 3 tick liên tiếp */
bool isr_wait_debounced_press(const SimulatedHw_t *hw, uint32_t timeout_ms);

/* Phát hiện SysTick watchdog: trả về số tick thực tế tăng trong khoảng wait_ticks */
uint32_t isr_measure_ticks(const SimulatedHw_t *hw, uint32_t target_delta);

#endif /* ISR_ENGINE_H */

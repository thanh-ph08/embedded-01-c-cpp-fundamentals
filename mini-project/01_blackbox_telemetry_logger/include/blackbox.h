#ifndef BLACKBOX_H
#define BLACKBOX_H

#include <stdbool.h>
#include <stdint.h>

/*
 * ============================================================================
 * MINI-PROJECT 01: ROBOT / DRONE BLACK-BOX TELEMETRY LOGGER (0 BYTE MALLOC)
 * ============================================================================
 * Yêu cầu bộ nhớ (kiểm tra tự động bằng tests/check_budget.ps1):
 *   1. Bảng sin Q15 (256 phần tử int16_t = 512 B) PHẢI nằm ở .rodata (.rdata).
 *   2. Cấu hình PID mặc định (non-zero) nằm ở .data (<= 64 B).
 *   3. Bộ đệm vòng BLACKBOX_MAX_FRAMES (256 frame) PHẢI nằm ở .bss (0 B Flash).
 *   4. Tuyệt đối KHÔNG dùng malloc / calloc / realloc / free.
 *   5. Không tạo mảng frame lớn trên Stack.
 */

#define BLACKBOX_MAX_FRAMES 256u
#define SIN_LUT_LEN         256u

typedef struct {
    uint32_t timestamp_ms;
    int16_t  pitch_cdeg;   /* Góc pitch theo đơn vị 0.01 độ (centi-degree) */
    int16_t  roll_cdeg;    /* Góc roll theo đơn vị 0.01 độ */
    uint16_t battery_mv;   /* Điện áp pin (mV) */
    uint16_t motor_pwm;    /* Giá trị CCR PWM (0..1000) */
} TelemetryFrame_t;

typedef struct {
    float kp;
    float ki;
    float kd;
} PidConfig_t;

_Static_assert(sizeof(TelemetryFrame_t) <= 16u, "Keep TelemetryFrame_t compact!");
_Static_assert((BLACKBOX_MAX_FRAMES & (BLACKBOX_MAX_FRAMES - 1u)) == 0u,
               "BLACKBOX_MAX_FRAMES must be a power of 2");

void     blackbox_init(void);
void     blackbox_record(const TelemetryFrame_t *frame);
bool     blackbox_get_latest(TelemetryFrame_t *out_frame);
bool     blackbox_get_by_age(uint32_t age, TelemetryFrame_t *out_frame);
uint32_t blackbox_count(void);
int16_t  blackbox_lookup_sin_q15(uint8_t phase_idx);

PidConfig_t blackbox_get_pid(void);
void        blackbox_set_pid(const PidConfig_t *cfg);

#endif /* BLACKBOX_H */

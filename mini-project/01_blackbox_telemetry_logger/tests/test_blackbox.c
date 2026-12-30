#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "blackbox.h"

int main(void)
{
    printf("=== TEST MINI-PROJECT 01: BLACK-BOX TELEMETRY LOGGER ===\n");

    blackbox_init();
    assert(blackbox_count() == 0u);

    TelemetryFrame_t out = {0};
    assert(blackbox_get_latest(&out) == false);

    /* 1. Kiem tra gia tri PID mac dinh (.data non-zero) & cap nhat */
    PidConfig_t pid = blackbox_get_pid();
    assert(pid.kp > 0.0f && pid.kd >= 0.0f);
    PidConfig_t new_pid = { .kp = 2.5f, .ki = 0.05f, .kd = 0.18f };
    blackbox_set_pid(&new_pid);
    pid = blackbox_get_pid();
    assert(fabsf(pid.kp - 2.5f) < 1e-5f);
    assert(fabsf(pid.ki - 0.05f) < 1e-5f);
    assert(fabsf(pid.kd - 0.18f) < 1e-5f);

    /* 2. Kiem tra bang tra cuu Q15 sine (.rodata) */
    int16_t s0   = blackbox_lookup_sin_q15(0u);     /* sin(0)      ~= 0      */
    int16_t s64  = blackbox_lookup_sin_q15(64u);    /* sin(pi/2)   ~= +32767 */
    int16_t s128 = blackbox_lookup_sin_q15(128u);   /* sin(pi)     ~= 0      */
    int16_t s192 = blackbox_lookup_sin_q15(192u);   /* sin(3pi/2)  ~= -32767 */
    assert(abs(s0) < 200);
    assert(s64 > 32500);
    assert(abs(s128) < 200);
    assert(s192 < -32500);

    /* 3. Ghi 300 frame (vuot nguong 256) de kiem tra wrap-around */
    for (uint32_t i = 0; i < 300u; i++) {
        TelemetryFrame_t f = {
            .timestamp_ms = i * 2u,
            .pitch_cdeg   = (int16_t)((int32_t)i * 10 - 1500),
            .roll_cdeg    = (int16_t)(blackbox_lookup_sin_q15((uint8_t)i) / 100),
            .battery_mv   = (uint16_t)(12600u - i),
            .motor_pwm    = (uint16_t)(500u + (i % 400u))
        };
        blackbox_record(&f);
    }

    assert(blackbox_count() == BLACKBOX_MAX_FRAMES);
    assert(blackbox_get_latest(&out) == true);
    assert(out.timestamp_ms == 299u * 2u);
    assert(out.battery_mv == 12600u - 299u);

    /* Frame cu nhat con lai phai la frame #44 (age = 255) */
    assert(blackbox_get_by_age(255u, &out) == true);
    assert(out.timestamp_ms == 44u * 2u);
    assert(blackbox_get_by_age(256u, &out) == false);

    printf("ALL BLACK-BOX TESTS PASSED! (300 frames recorded, 256 retained, Q15 LUT OK)\n");
    return 0;
}

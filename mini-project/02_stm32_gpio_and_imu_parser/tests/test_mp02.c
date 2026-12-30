#include <assert.h>
#include <stdio.h>
#include "stm32f411_gpio.h"
#include "imu_frame.h"

int main(void)
{
    printf("=== TEST MINI-PROJECT 02: STM32 GPIO DRIVER & IMU PARSER ===\n");

    /* 1. Test GPIO RMW không ghi đè pin lân cận */
    GPIO_RegDef_t port = {0};
    gpio_set_mode(&port, 5u, GPIO_MODE_OUTPUT);
    gpio_set_mode(&port, 9u, GPIO_MODE_AF);
    gpio_set_mode(&port, 15u, GPIO_MODE_ANALOG);
    assert(((port.MODER >> 10) & 0x3u) == GPIO_MODE_OUTPUT);
    assert(((port.MODER >> 18) & 0x3u) == GPIO_MODE_AF);
    assert(((port.MODER >> 30) & 0x3u) == GPIO_MODE_ANALOG);

    /* Đổi lại pin 5 không được làm hỏng pin 9 và pin 15 */
    gpio_set_mode(&port, 5u, GPIO_MODE_INPUT);
    assert(((port.MODER >> 10) & 0x3u) == GPIO_MODE_INPUT);
    assert(((port.MODER >> 18) & 0x3u) == GPIO_MODE_AF);
    assert(((port.MODER >> 30) & 0x3u) == GPIO_MODE_ANALOG);

    /* 2. Test Alternate Function cho cả AFR[0] (pin 0..7) và AFR[1] (pin 8..15) */
    gpio_set_alt_func(&port, 2u, 7u);  /* USART2_TX -> AF7 trên PA2 */
    gpio_set_alt_func(&port, 9u, 7u);  /* USART1_TX -> AF7 trên PA9 */
    assert(((port.AFR[0] >> 8) & 0xFu) == 7u);
    assert(((port.AFR[1] >> 4) & 0xFu) == 7u);

    /* 3. Test ghi atomic BSRR */
    gpio_write_pin(&port, 5u, true);
    assert(port.BSRR == (1u << 5));
    gpio_write_pin(&port, 5u, false);
    assert(port.BSRR == (1u << (5u + 16u)));

    port.IDR = (1u << 13);
    assert(gpio_read_pin(&port, 13u) == true);
    assert(gpio_read_pin(&port, 12u) == false);

    /* 4. Test giải mã IMU Big-Endian (kể cả số âm bù 2) + CRC-8 */
    uint8_t frame[IMU_FRAME_SIZE] = {
        IMU_FRAME_HEADER,
        0xFCu, 0x18u, /* ax = -1000 */
        0x03u, 0xE8u, /* ay = +1000 */
        0x40u, 0x00u, /* az = +16384 (~1g) */
        0x01u, 0x00u, /* temp = +256 */
        0xFFu, 0xF6u, /* gx = -10 */
        0x00u, 0x0Au, /* gy = +10 */
        0x80u, 0x00u, /* gz = -32768 */
        0x00u         /* placeholder CRC */
    };
    frame[15] = imu_crc8(frame, 15u);

    ImuSample_t s = {0};
    assert(imu_parse_frame(frame, &s) == true);
    assert(s.ax == -1000 && s.ay == 1000 && s.az == 16384);
    assert(s.temp_raw == 256);
    assert(s.gx == -10 && s.gy == 10 && s.gz == -32768);

    /* Lật 1 bit -> parser BẮT BUỘC từ chối */
    frame[3] ^= 0x01u;
    assert(imu_parse_frame(frame, &s) == false);

    printf("ALL MP02 TESTS PASSED! (GPIO RMW/AFR/BSRR + Big-Endian IMU CRC-8)\n");
    return 0;
}

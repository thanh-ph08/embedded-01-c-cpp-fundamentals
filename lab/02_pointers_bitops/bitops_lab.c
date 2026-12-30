#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/*
 * ============================================================================
 * LAB 02: CON TRỎ THANH GHI, STRUCT PADDING, THAO TÁC BIT & FUNCTION POINTER
 * ============================================================================
 */

/* --- 1. So sánh Struct Padding vs Tối ưu thứ tự trường --- */
typedef struct {
    uint8_t  id;      /* 1B + 3B padding! */
    uint32_t tick_ms; /* 4B */
    uint8_t  flags;   /* 1B + 3B padding! */
} BadPacket_t;

typedef struct {
    uint32_t tick_ms; /* 4B */
    uint8_t  id;      /* 1B */
    uint8_t  flags;   /* 1B + 2B padding */
} GoodPacket_t;

/* --- 2. Mô phỏng thanh ghi STM32F411 GPIO_TypeDef (RM0383) --- */
typedef struct {
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
} SimGpio_t;

#define GPIO_MODE_INPUT   0u
#define GPIO_MODE_OUTPUT  1u
#define GPIO_MODE_AF      2u
#define GPIO_MODE_ANALOG  3u

static void sim_gpio_set_mode(SimGpio_t *port, uint8_t pin, uint32_t mode)
{
    uint32_t shift = (uint32_t)pin * 2u;
    /* Read-Modify-Write AN TOÀN: xóa đúng 2 bit rồi OR giá trị mới */
    port->MODER &= ~(0x3u << shift);
    port->MODER |=  ((mode & 0x3u) << shift);
}

/* --- 3. Giải mã Big-Endian int16_t từ cảm biến IMU (vd MPU6050) --- */
static int16_t decode_be_i16(const uint8_t *hi_lo)
{
    uint16_t raw = ((uint16_t)hi_lo[0] << 8) | (uint16_t)hi_lo[1];
    return (int16_t)raw;
}

/* --- 4. Bảng điều phối lệnh bằng Function Pointer --- */
typedef void (*CmdHandler_t)(uint32_t arg);
static void cmd_led(uint32_t arg)   { printf("  [CMD] LED   -> %s\n", arg ? "ON" : "OFF"); }
static void cmd_motor(uint32_t arg) { printf("  [CMD] MOTOR -> duty=%u%%\n", (unsigned)arg); }
static void cmd_reset(uint32_t arg) { (void)arg; printf("  [CMD] SYSTEM RESET\n"); }

static const CmdHandler_t g_cmd_table[] = { cmd_led, cmd_motor, cmd_reset };

int main(void)
{
    printf("=== LAB 02: POINTERS, PADDING, BIT OPS & FUNCTION POINTERS ===\n");
    printf("[Padding] sizeof(BadPacket_t)  = %zu B (offsets: id=%zu, tick=%zu, flags=%zu)\n",
           sizeof(BadPacket_t), offsetof(BadPacket_t, id),
           offsetof(BadPacket_t, tick_ms), offsetof(BadPacket_t, flags));
    printf("[Padding] sizeof(GoodPacket_t) = %zu B (offsets: tick=%zu, id=%zu, flags=%zu)\n",
           sizeof(GoodPacket_t), offsetof(GoodPacket_t, tick_ms),
           offsetof(GoodPacket_t, id), offsetof(GoodPacket_t, flags));

    SimGpio_t gpioa = {0};
    sim_gpio_set_mode(&gpioa, 5u, GPIO_MODE_OUTPUT);
    sim_gpio_set_mode(&gpioa, 9u, GPIO_MODE_AF);
    sim_gpio_set_mode(&gpioa, 5u, GPIO_MODE_INPUT); /* Không được làm hỏng pin 9! */
    printf("[MMIO]    GPIOA->MODER = 0x%08X (Pin9=AF=%u, Pin5=IN=%u)\n",
           (unsigned)gpioa.MODER,
           (unsigned)((gpioa.MODER >> 18) & 0x3u),
           (unsigned)((gpioa.MODER >> 10) & 0x3u));

    /* -1000 = 0xFC18 ở dạng bù 2 Big-Endian */
    const uint8_t imu_bytes[4] = { 0xFCu, 0x18u, 0x40u, 0x00u };
    printf("[Endian]  accel_x = %d | accel_z = %d\n",
           (int)decode_be_i16(&imu_bytes[0]),
           (int)decode_be_i16(&imu_bytes[2]));

    printf("[FnPtr]   Dispatching 3 commands via table in .rodata:\n");
    g_cmd_table[0](1u);
    g_cmd_table[1](75u);
    g_cmd_table[2](0u);
    return 0;
}

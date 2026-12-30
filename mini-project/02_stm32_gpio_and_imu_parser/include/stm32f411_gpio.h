#ifndef STM32F411_GPIO_H
#define STM32F411_GPIO_H

#include <stdbool.h>
#include <stdint.h>

/*
 * Bản đồ thanh ghi GPIO đúng chuẩn STM32F411 Reference Manual (RM0383, Section 8.4)
 */
typedef struct {
    volatile uint32_t MODER;    /* 0x00: Mode register (2 bit / pin) */
    volatile uint32_t OTYPER;   /* 0x04: Output type (1 bit / pin) */
    volatile uint32_t OSPEEDR;  /* 0x08: Output speed (2 bit / pin) */
    volatile uint32_t PUPDR;    /* 0x0C: Pull-up/pull-down (2 bit / pin) */
    volatile uint32_t IDR;      /* 0x10: Input data register (RO) */
    volatile uint32_t ODR;      /* 0x14: Output data register */
    volatile uint32_t BSRR;     /* 0x18: Bit set/reset register (atomic!) */
    volatile uint32_t LCKR;     /* 0x1C: Configuration lock register */
    volatile uint32_t AFR[2];   /* 0x20-0x24: Alternate function (4 bit / pin) */
} GPIO_RegDef_t;

typedef enum {
    GPIO_MODE_INPUT  = 0u,
    GPIO_MODE_OUTPUT = 1u,
    GPIO_MODE_AF     = 2u,
    GPIO_MODE_ANALOG = 3u
} GpioMode_t;

/* Cài đặt các hàm sau trong src/stm32f411_gpio.c */
void gpio_set_mode(GPIO_RegDef_t *port, uint8_t pin, GpioMode_t mode);
void gpio_set_alt_func(GPIO_RegDef_t *port, uint8_t pin, uint8_t af_num);
/* BẮT BUỘC ghi qua BSRR (lower 16 bit = SET, upper 16 bit = RESET) — atomic! */
void gpio_write_pin(GPIO_RegDef_t *port, uint8_t pin, bool high);
void gpio_toggle_pin(GPIO_RegDef_t *port, uint8_t pin);
bool gpio_read_pin(const GPIO_RegDef_t *port, uint8_t pin);

#endif /* STM32F411_GPIO_H */

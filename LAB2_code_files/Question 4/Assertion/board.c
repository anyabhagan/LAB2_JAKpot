#include <stdint.h>

#include "board.h"
#include "FreeRTOSConfig.h"

#if configCPU_CLOCK_HZ != 8000000UL
#error "This board driver configures an 8 MHz CPU clock"
#endif

#define REG8(address)   (*(volatile uint8_t *)(address))
#define REG16(address)  (*(volatile uint16_t *)(address))
#define REG32(address)  (*(volatile uint32_t *)(address))
#define BIT(n)          (1UL << (n))

#define PM_CPUSEL       REG8(0x40000408UL)
#define PM_APBAMASK     REG32(0x40000418UL)
#define PM_APBBMASK     REG32(0x4000041CUL)
#define PM_APBCMASK     REG32(0x40000420UL)
#define SYS_PCLKSR      REG32(0x4000080CUL)
#define SYS_OSC8M       REG32(0x40000820UL)

#define GCLK_STATUS     REG8(0x40000C01UL)
#define GCLK_CLKCTRL    REG16(0x40000C02UL)
#define GCLK_GENCTRL    REG32(0x40000C04UL)
#define GCLK_GENDIV     REG32(0x40000C08UL)

#define PORTB_BASE      0x41004480UL
#define PORTB_DIRSET    REG32(PORTB_BASE + 0x08UL)
#define PORTB_OUTCLR    REG32(PORTB_BASE + 0x14UL)
#define PORTB_OUTSET    REG32(PORTB_BASE + 0x18UL)
#define PORTB_PMUX(n)   REG8(PORTB_BASE + 0x30UL + (n))
#define PORTB_PINCFG(n) REG8(PORTB_BASE + 0x40UL + (n))

#define SERCOM5_BASE    0x42001C00UL
#define UART_CTRLA      REG32(SERCOM5_BASE + 0x00UL)
#define UART_CTRLB      REG32(SERCOM5_BASE + 0x04UL)
#define UART_BAUD       REG16(SERCOM5_BASE + 0x0CUL)
#define UART_INTFLAG    REG8(SERCOM5_BASE + 0x18UL)
#define UART_SYNCBUSY   REG32(SERCOM5_BASE + 0x1CUL)
#define UART_DATA       REG16(SERCOM5_BASE + 0x28UL)

static void wait_for_gclk(void)
{
    while ((GCLK_STATUS & BIT(7)) != 0U) {}
}

static void clock_init(void)
{
    PM_APBAMASK |= BIT(2) | BIT(3);

    /* Enable the 8 MHz oscillator at divide-by-one. */
    SYS_OSC8M = (SYS_OSC8M & ~(BIT(7) | (3UL << 8))) | BIT(1);
    while ((SYS_PCLKSR & BIT(3)) == 0U) {}

    wait_for_gclk();
    GCLK_GENDIV = 1UL << 8;
    wait_for_gclk();
    GCLK_GENCTRL = (6UL << 8) | BIT(16);
    wait_for_gclk();

    PM_CPUSEL = 0U;
}

static void uart_init(void)
{
    PM_APBCMASK |= BIT(7);

    GCLK_CLKCTRL = BIT(14) | 19U;  /* SERCOM slow clock */
    wait_for_gclk();
    GCLK_CLKCTRL = BIT(14) | 25U;  /* SERCOM5 core clock */
    wait_for_gclk();

    UART_CTRLA = BIT(0);
    while ((UART_SYNCBUSY & BIT(0)) != 0U ||
           (UART_CTRLA & BIT(0)) != 0U) {}

    /* Connect D14/PB22 to SERCOM5 PAD2. */
    PORTB_PMUX(11) = (PORTB_PMUX(11) & 0xF0U) | 3U;
    PORTB_PINCFG(22) = BIT(0);

    /* Internal clock, PAD2 transmit, 9600 baud, 8N1. */
    UART_CTRLA = BIT(30) | BIT(16) | BIT(2);
    UART_BAUD = 64278U;
    UART_CTRLB = BIT(16);
    while ((UART_SYNCBUSY & BIT(2)) != 0U) {}

    UART_CTRLA |= BIT(1);
    while ((UART_SYNCBUSY & BIT(1)) != 0U) {}
}

void board_init(void)
{
    clock_init();

    /* The onboard user LED is on PB08. */
    PM_APBBMASK |= BIT(3);
    PORTB_PINCFG(8) = 0U;
    PORTB_OUTCLR = BIT(8);
    PORTB_DIRSET = BIT(8);

    uart_init();
}

void board_led_on(void)
{
    PORTB_OUTSET = BIT(8);
}

void board_led_off(void)
{
    PORTB_OUTCLR = BIT(8);
}

void board_uart_write(const char *text)
{
    while (*text != '\0') {
        while ((UART_INTFLAG & BIT(0)) == 0U) {}
        UART_DATA = (uint8_t)*text++;
    }
}
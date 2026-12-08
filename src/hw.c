/* hw.c - low-level setup for the NUCLEO-L476RG: clock, serial port (USART2) and timer.
 * Registers are accessed by address (see the STM32L476 reference manual, RM0351), so this
 * file needs no vendor headers. Sending and receiving bytes is done in asm_utils.s. */
#include "hw.h"

#define REG32(addr)   (*(volatile uint32_t *)(addr))

/* Reset and clock control */
#define RCC_BASE      0x40021000u
#define RCC_CR        REG32(RCC_BASE + 0x00u)
#define RCC_CFGR      REG32(RCC_BASE + 0x08u)
#define RCC_AHB2ENR   REG32(RCC_BASE + 0x4Cu)
#define RCC_APB1ENR1  REG32(RCC_BASE + 0x58u)
#define RCC_CR_HSION        (1u << 8)
#define RCC_CR_HSIRDY       (1u << 10)
#define RCC_CFGR_SW_MASK    0x3u
#define RCC_CFGR_SW_HSI16   0x1u
#define RCC_CFGR_SWS_MASK   0xCu
#define RCC_CFGR_SWS_HSI16  0x4u
#define RCC_AHB2ENR_GPIOAEN (1u << 0)
#define RCC_APB1ENR1_USART2EN (1u << 17)

/* GPIOA: PA2 = USART2_TX, PA3 = USART2_RX (wired to the ST-Link virtual COM port) */
#define GPIOA_BASE    0x48000000u
#define GPIOA_MODER   REG32(GPIOA_BASE + 0x00u)
#define GPIOA_AFRL    REG32(GPIOA_BASE + 0x20u)

/* USART2 (the byte-level send/receive routines are in asm_utils.s) */
#define USART2_BASE   0x40004400u
#define USART2_CR1    REG32(USART2_BASE + 0x00u)
#define USART2_BRR    REG32(USART2_BASE + 0x0Cu)
#define USART_CR1_UE  (1u << 0)
#define USART_CR1_RE  (1u << 2)
#define USART_CR1_TE  (1u << 3)
#define BAUD_RATE     115200u

/* Cortex-M4 debug units: the DWT cycle counter */
#define DEMCR         REG32(0xE000EDFCu)
#define DWT_CTRL      REG32(0xE0001000u)
#define DWT_CYCCNT    REG32(0xE0001004u)

/* provided by the project's system_stm32l4xx.c */
extern uint32_t SystemCoreClock;
void SystemCoreClockUpdate(void);

void hw_init(void)
{
    /* Run from the internal 16 MHz oscillator: more accurate for 115200 baud than the 4 MHz default. */
    RCC_CR |= RCC_CR_HSION;
    while (!(RCC_CR & RCC_CR_HSIRDY)) { }
    RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_SW_MASK) | RCC_CFGR_SW_HSI16;
    while ((RCC_CFGR & RCC_CFGR_SWS_MASK) != RCC_CFGR_SWS_HSI16) { }
    SystemCoreClockUpdate();                         /* refresh the CMSIS clock variable */

    RCC_AHB2ENR  |= RCC_AHB2ENR_GPIOAEN;
    RCC_APB1ENR1 |= RCC_APB1ENR1_USART2EN;
    (void)RCC_APB1ENR1;                              /* read back: lets the clock settle */

    GPIOA_MODER = (GPIOA_MODER & ~((3u << 4) | (3u << 6))) | ((2u << 4) | (2u << 6));   /* alternate function */
    GPIOA_AFRL  = (GPIOA_AFRL  & ~((0xFu << 8) | (0xFu << 12))) | ((7u << 8) | (7u << 12)); /* AF7 = USART2 */

    uint32_t ppre1 = (RCC_CFGR >> 8) & 7u;           /* APB1 prescaler: 0xx = /1, 100 = /2 ... 111 = /16 */
    uint32_t pclk1 = SystemCoreClock >> ((ppre1 & 4u) ? (ppre1 & 3u) + 1u : 0u);

    USART2_CR1 = 0;
    USART2_BRR = (pclk1 + BAUD_RATE / 2u) / BAUD_RATE;   /* rounded divider, 8N1 */
    USART2_CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;

    DEMCR     |= (1u << 24);                         /* enable the trace unit that owns the counter */
    DWT_CYCCNT = 0;
    DWT_CTRL  |= 1u;                                 /* start counting CPU cycles */
}

void hw_halt(void)
{
    for (;;) { }
}

uint32_t hw_cycles(void)
{
    return DWT_CYCCNT;
}

/* Milliseconds from the cycle counter. The counter wraps every ~268 s at 16 MHz, so call this
 * (directly or via io_ms) more often than that while measuring a time span. */
uint32_t hw_ms(void)
{
    static uint32_t last, leftover, ms;
    uint32_t per_ms = SystemCoreClock / 1000u;
    uint32_t now = DWT_CYCCNT;

    leftover += now - last;                          /* unsigned subtraction is wrap-safe */
    last = now;
    ms += leftover / per_ms;
    leftover %= per_ms;
    return ms;
}

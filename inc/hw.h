/* hw.h - the only hardware-specific layer (STM32L476RG). Everything else is portable C. */
#ifndef HW_H
#define HW_H
#include <stdint.h>

void     hw_init(void);      /* 16 MHz clock, USART2 on the ST-Link virtual COM port, cycle counter */
uint32_t hw_ms(void);        /* milliseconds since hw_init (call at least every few minutes) */
void     hw_halt(void);      /* stop the program until the board is reset (Quit) */
uint32_t hw_cycles(void);    /* free-running CPU cycle count, used as a source of randomness */

#endif

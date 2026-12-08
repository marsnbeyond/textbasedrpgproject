/* asm_utils.h - C prototypes for the assembly routines in asm_utils.s. */
#ifndef ASM_UTILS_H
#define ASM_UTILS_H
#include <stdint.h>

/* Implemented in Core/Src/asm_utils.s (ARM Thumb-2 assembly). */
uint32_t asm_strlen(const char *s);                   /* length of string          */
int      asm_streq_ci(const char *a, const char *b);  /* 1 if equal, ignoring case */
int32_t  asm_parse_uint(const char *s);               /* "123" -> 123, bad -> -1   */
uint32_t asm_rand_next(uint32_t state);               /* LCG random number step    */
void     asm_uart_putc(char c);                       /* send one char on USART2   */
char     asm_uart_getc(void);                         /* wait for one char (USART2)*/
int      asm_uart_ready(void);                        /* 1 if a char is waiting    */

#endif

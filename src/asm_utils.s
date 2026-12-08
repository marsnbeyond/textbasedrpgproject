/* ============================================================================
 * asm_utils.s : assembly half of the game (ARM Cortex-M4, Thumb-2, GNU syntax)
 *
 *   asm_strlen      uint32_t asm_strlen(const char *s)
 *   asm_streq_ci    int      asm_streq_ci(const char *a, const char *b)
 *   asm_parse_uint  int32_t  asm_parse_uint(const char *s)
 *   asm_rand_next   uint32_t asm_rand_next(uint32_t state)
 *   asm_uart_putc   void     asm_uart_putc(char c)
 *   asm_uart_getc   char     asm_uart_getc(void)
 *   asm_uart_ready  int      asm_uart_ready(void)   1 if a char is waiting (non-blocking)
 *
 * AAPCS: arguments in r0-r3, result in r0, r0-r3/r12 may be freely used.
 * USART2 registers (STM32L476): base 0x40004400
 *     ISR = +0x1C  (bit5 RXNE, bit7 TXE, bit3 ORE)
 *     ICR = +0x20  (bit3 ORECF)
 *     RDR = +0x24
 *     TDR = +0x28
 * ========================================================================== */
    .syntax unified
    .cpu    cortex-m4
    .thumb
    .text

/* ---- uint32_t asm_strlen(const char *s) -------------------------------- */
    .global asm_strlen
    .type   asm_strlen, %function
asm_strlen:
    mov     r1, r0              @ r1 walks the string, r0 keeps the start
1:  ldrb    r2, [r1], #1        @ read a byte, advance pointer
    cmp     r2, #0
    bne     1b                  @ until the NUL terminator
    sub     r0, r1, r0          @ bytes read, including the NUL
    sub     r0, r0, #1          @ do not count the NUL
    bx      lr
    .size   asm_strlen, .-asm_strlen

/* ---- int asm_streq_ci(const char *a, const char *b) -------------------- */
/* returns 1 if the strings match ignoring upper/lower case, else 0          */
    .global asm_streq_ci
    .type   asm_streq_ci, %function
asm_streq_ci:
1:  ldrb    r2, [r0], #1        @ next char of a
    ldrb    r3, [r1], #1        @ next char of b
    cmp     r2, #65             @ 'A'
    blo     2f
    cmp     r2, #90             @ 'Z'
    bhi     2f
    add     r2, r2, #32         @ make lower case
2:  cmp     r3, #65
    blo     3f
    cmp     r3, #90
    bhi     3f
    add     r3, r3, #32
3:  cmp     r2, r3
    bne     4f                  @ mismatch
    cmp     r2, #0
    bne     1b                  @ equal and not at the end: keep going
    mov     r0, #1              @ both ended together: equal
    bx      lr
4:  mov     r0, #0
    bx      lr
    .size   asm_streq_ci, .-asm_streq_ci

/* ---- int32_t asm_parse_uint(const char *s) ----------------------------- */
/* decimal digits only. returns the value, or -1 if empty / not all digits   */
    .global asm_parse_uint
    .type   asm_parse_uint, %function
asm_parse_uint:
    mov     r1, #0              @ accumulator
    mov     r3, #0              @ number of digits seen
1:  ldrb    r2, [r0], #1
    cmp     r2, #0
    beq     3f                  @ end of string
    sub     r2, r2, #48         @ '0'
    cmp     r2, #9
    bhi     4f                  @ unsigned compare: also catches chars below '0'
    add     r1, r1, r1, lsl #2  @ acc = acc * 5
    add     r1, r2, r1, lsl #1  @ acc = digit + (acc * 5) * 2  = acc*10 + digit
    add     r3, r3, #1
    b       1b
3:  cmp     r3, #0
    beq     4f                  @ no digits at all
    mov     r0, r1
    bx      lr
4:  mvn     r0, #0              @ -1
    bx      lr
    .size   asm_parse_uint, .-asm_parse_uint

/* ---- uint32_t asm_rand_next(uint32_t state) ---------------------------- */
/* linear congruential generator: state = state * 1664525 + 1013904223       */
    .global asm_rand_next
    .type   asm_rand_next, %function
asm_rand_next:
    ldr     r1, =1664525
    ldr     r2, =1013904223
    mul     r0, r0, r1
    add     r0, r0, r2
    bx      lr
    .ltorg
    .size   asm_rand_next, .-asm_rand_next

/* ---- void asm_uart_putc(char c) ---------------------------------------- */
    .global asm_uart_putc
    .type   asm_uart_putc, %function
asm_uart_putc:
    ldr     r1, =0x40004400     @ USART2 base
1:  ldr     r2, [r1, #0x1C]     @ ISR
    tst     r2, #0x80           @ TXE: transmit register empty?
    beq     1b
    strb    r0, [r1, #0x28]     @ TDR = c
    bx      lr
    .ltorg
    .size   asm_uart_putc, .-asm_uart_putc

/* ---- char asm_uart_getc(void) ------------------------------------------ */
    .global asm_uart_getc
    .type   asm_uart_getc, %function
asm_uart_getc:
    ldr     r1, =0x40004400
1:  ldr     r2, [r1, #0x1C]     @ ISR
    tst     r2, #0x08           @ ORE: overrun error would freeze RX, so clear it
    beq     2f
    mov     r3, #0x08
    str     r3, [r1, #0x20]     @ ICR.ORECF = 1
2:  tst     r2, #0x20           @ RXNE: a character has arrived?
    beq     1b
    ldrb    r0, [r1, #0x24]     @ RDR
    bx      lr
    .ltorg
    .size   asm_uart_getc, .-asm_uart_getc

/* ---- int asm_uart_ready(void) ------------------------------------------ */
/* non-blocking: returns 1 if a received character is waiting, else 0       */
    .global asm_uart_ready
    .type   asm_uart_ready, %function
asm_uart_ready:
    ldr     r1, =0x40004400
    ldr     r2, [r1, #0x1C]     @ ISR
    tst     r2, #0x08           @ ORE set? clear it so RX keeps working
    itt     ne
    movne   r3, #0x08
    strne   r3, [r1, #0x20]     @ ICR.ORECF = 1
    ubfx    r0, r2, #5, #1      @ RXNE bit
    bx      lr
    .ltorg
    .size   asm_uart_ready, .-asm_uart_ready

    .end

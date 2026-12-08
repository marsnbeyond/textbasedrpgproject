/* io.c - terminal input/output, timing helpers and random numbers.
 * Bytes travel through the assembly routines in asm_utils.s; hardware setup is in hw.c. */
#include <stddef.h>
#include "io.h"
#include "hw.h"
#include "asm_utils.h"

#define USE_ANSI_CLEAR 1   /* 1: clear screen with an ANSI code (PuTTY, Tera Term); 0: print blank lines */

static uint32_t rng_state = 0x2545F491u;   /* seed for the assembly random number generator */

void io_init(void)
{
    hw_init();
}

void io_putc(char c)
{
    if (c == '\n') asm_uart_putc('\r');    /* terminals need CR+LF for a new line */
    asm_uart_putc(c);
}

void io_puts(const char *s)
{
    while (*s) io_putc(*s++);
}

void io_putnum(int n)
{
    char tmp[12];
    int i = 0;
    if (n < 0) { io_putc('-'); n = -n; }
    if (n == 0) tmp[i++] = '0';
    while (n > 0) { tmp[i++] = (char)('0' + n % 10); n /= 10; }
    while (i > 0) io_putc(tmp[--i]);
}

void io_cls(void)
{
#if USE_ANSI_CLEAR
    io_puts("\x1b[2J\x1b[H");
#else
    for (int i = 0; i < 30; i++) io_puts("\n");
#endif
}

/* Read one line. Accepts CR, LF or CR+LF as Enter. Arrow and function keys (which arrive
 * as escape sequences) are ignored so they do not put junk in the text. */
int io_getline(char *buf, int max)
{
    static char prev = 0;     /* previous character, used to swallow the LF of a CR+LF pair */
    int len = 0;
    int esc = 0;              /* 0 normal, 1 just saw ESC, 2 inside an escape sequence */

    for (;;) {
        char c = asm_uart_getc();
        rng_stir();                                  /* human typing time is random */

        if (esc == 1) {
            esc = (c == '[' || c == 'O') ? 2 : 0;
            if (esc) continue;                       /* otherwise handle c as a normal key */
        } else if (esc == 2) {
            if (c >= '@' && c <= '~') esc = 0;       /* final byte ends the sequence */
            continue;
        }
        if (c == 0x1B) { esc = 1; continue; }

        if (c == '\n' && prev == '\r') { prev = c; continue; }
        prev = c;

        if (c == '\r' || c == '\n') {
            io_puts("\n");
            break;
        } else if (c == 0x08 || c == 0x7F) {         /* backspace / delete */
            if (len > 0) { len--; io_puts("\b \b"); }
        } else if (c >= 0x20 && c < 0x7F && len < max - 1) {
            buf[len++] = c;
            io_putc(c);                              /* echo */
        }
    }
    while (len > 0 && buf[len - 1] == ' ') len--;    /* trim trailing spaces */
    buf[len] = '\0';
    return len;
}

int io_kbhit(void)
{
    return asm_uart_ready();
}

void io_flush_input(void)
{
    while (io_kbhit()) (void)asm_uart_getc();
}

uint32_t io_ms(void)
{
    return hw_ms();
}

void io_delay_ms(uint32_t ms)
{
    uint32_t t0 = io_ms();
    while (io_ms() - t0 < ms) { }
}

void io_pause(void)
{
    char tmp[4];
    io_puts("\n[ press ENTER to continue ]");
    io_getline(tmp, (int)sizeof tmp);
}

uint32_t rng_next(void)
{
    rng_state = asm_rand_next(rng_state);            /* assembly linear congruential generator */
    return (rng_state >> 16) & 0xFFFFu;
}

void rng_stir(void)
{
    rng_state ^= hw_cycles();
}

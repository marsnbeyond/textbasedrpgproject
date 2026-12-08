/* io.h - terminal input/output over the serial port, timing helpers and random numbers. */
#ifndef IO_H
#define IO_H
#include <stdint.h>

void     io_init(void);                    /* set up the hardware (see hw.c) */
void     io_putc(char c);
void     io_puts(const char *s);           /* '\n' is sent as "\r\n" */
void     io_putnum(int n);
int      io_getline(char *buf, int max);   /* blocking; echoes, handles backspace; returns length */
int      io_kbhit(void);                   /* 1 if a key is waiting (non-blocking) */
void     io_flush_input(void);             /* discard pending keys */
uint32_t io_ms(void);                      /* milliseconds since start */
void     io_delay_ms(uint32_t ms);
void     io_cls(void);                     /* clear the terminal screen */
void     io_pause(void);                   /* "press ENTER to continue" */
uint32_t rng_next(void);                   /* random number 0..65535 */
void     rng_stir(void);                   /* mix in timing so every play differs */

#endif

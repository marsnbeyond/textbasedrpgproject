/* PC-only stand-ins for the STM32 hardware, so the game can be played in a Linux/macOS/WSL terminal.
 * NOT part of the STM32 project. */
#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <stdint.h>
#include <time.h>
#include <unistd.h>
#include <sys/select.h>

uint32_t asm_strlen(const char *s) { return (uint32_t)strlen(s); }
int asm_streq_ci(const char *a, const char *b) { return strcasecmp(a, b) == 0; }
int32_t asm_parse_uint(const char *s) { if (!*s) return -1; int32_t v = 0; for (; *s; s++) { if (*s < '0' || *s > '9') return -1; v = v * 10 + (*s - '0'); } return v; }
uint32_t asm_rand_next(uint32_t s) { return s * 1664525u + 1013904223u; }
void asm_uart_putc(char c) { putchar(c); fflush(stdout); }
char asm_uart_getc(void) { int c = getchar(); if (c == EOF) exit(0); return (char)c; }
int asm_uart_ready(void) { fd_set f; struct timeval tv = {0, 0}; FD_ZERO(&f); FD_SET(0, &f); if (select(1, &f, NULL, NULL, &tv) > 0) return 1; usleep(500); return 0; }

void hw_init(void) { }
void hw_halt(void) { exit(0); }
uint32_t hw_ms(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint32_t)(t.tv_sec * 1000u + t.tv_nsec / 1000000u); }
uint32_t hw_cycles(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint32_t)(t.tv_nsec); }

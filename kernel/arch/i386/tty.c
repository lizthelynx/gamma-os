#include <arch/i386/tty.h>
#include <stddef.h>
#include <stdint.h>

#define VGA_MEMORY 0xB8000
#define VGA_WIDTH 80
#define CURRENT_INDEX tty_y * VGA_WIDTH + tty_x

volatile uint16_t *terminal_buffer = (uint16_t *)VGA_MEMORY;
size_t tty_y = 0;
size_t tty_x = 0;

void tty_putchar(char c) {
    terminal_buffer[CURRENT_INDEX] = c | 0x07 << 8;
    tty_x++;
}

void tty_puts(const char *s) {
    do {
        tty_putchar(*s);
    } while (s++);
}

/* Author: LizTheLynx (lizthelynx@proton.me)
   Date: December 6, 2026
   License: MIT */

#include <arch/i386/tty.h>
#include <arch/i386/port.h>
#include <stddef.h>
#include <stdint.h>

#define VGA_MEMORY 0xB8000
#define VGA_WIDTH 80
#define CURRENT_INDEX tty_y * VGA_WIDTH + tty_x

volatile uint16_t *terminal_buffer = (uint16_t *)VGA_MEMORY;
size_t tty_y;
size_t tty_x;

static void tty_enable_cursor(void) {
    port_out_byte(0x3D4, 0x0A);
    port_out_byte(0x3D5, (port_in_byte(0x3D5) & 0xC0) | 0);

    port_out_byte(0x3D4, 0x0B);
    port_out_byte(0x3D5, (port_in_byte(0x3D5) & 0xE0) | 15);
}

static void tty_update_cursor(size_t x, size_t y) {
    uint16_t pos = y * VGA_WIDTH + x;

    port_out_byte(0x3D4, 0x0F);
    port_out_byte(0x3D5, (uint8_t) (pos & 0xFF));
    port_out_byte(0x3D4, 0x0E);
    port_out_byte(0x3D5, (uint8_t) ((pos >> 8) & 0xFF));
}

void tty_initialize(void) {
    tty_y = 0;
    tty_x = 0;
    tty_enable_cursor();
    tty_update_cursor(tty_x, tty_y);
}

void tty_putchar(char c) {
    terminal_buffer[CURRENT_INDEX] = c | 0x07 << 8;
    tty_x++;
}

void tty_puts(const char *s) {
    do {
        tty_putchar(*s);
    } while (s++);

    tty_update_cursor(tty_x, tty_y);
}

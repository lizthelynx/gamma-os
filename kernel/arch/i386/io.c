/* Author: LizTheLynx (lizthelynx@proton.me)
   Date: December 6, 2026
   License: MIT */

#include <arch/i386/io.h>

void io_initialize(void) {
    tty_initialize();
}

void putchar(char c) {
    tty_putchar(c);
}

void puts(const char *s) {
    tty_puts(s);
}

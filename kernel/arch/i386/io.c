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

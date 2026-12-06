#ifndef ARCH_I386_IO_H
#define ARCH_I386_IO_H

#include <arch/i386/tty.h>

void io_initialize(void);
void putchar(char);
void puts(const char *);

#endif

/* Author: LizTheLynx (lizthelynx@proton.me)
   Date: December 6, 2026
   License: MIT */

#ifndef ARCH_I386_COM_H
#define ARCH_I386_COM_H

#include <stdint.h>

void com_initialize(uint8_t com_port);
void com_putchar(uint8_t com_port, char c);
void com_puts(uint8_t com_port, const char *s);

#endif

/* Author: LizTheLynx (lizthelynx@proton.me)
   Date: December 6, 2026
   License: MIT */

#include <arch/i386/com.h>

static void com_set_baud_rate(uint8_t com_port) {

}

void com_initialize(uint8_t com_port) {
    com_set_baud_rate(com_port);
}

void com_putchar(uint8_t com_port, char c) {

}

void com_puts(uint8_t com_port, const char *s) {

}

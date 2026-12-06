/* Author: LizTheLynx (lizthelynx@proton.me)
   Date: December 6, 2026
   License: MIT */

#ifndef ARCH_I386_PORT_H
#define ARCH_I386_PORT_H

#include <stdint.h>

static inline void port_out_byte(uint16_t port, uint8_t value) {
    asm volatile("outb %b0, %w1" : : "a"(value), "Nd"(port) : "memory");
}

static inline uint8_t port_in_byte(uint16_t port) {
    uint8_t ret;
    asm volatile("inb %w1, %b0" : "=a"(ret) : "Nd"(port) : "memory");
    return ret;
}

static inline void port_out_word(uint16_t port, uint16_t value) {
    asm volatile("outw %w0, %w1" : : "a"(value), "Nd"(port) : "memory");
}

static inline uint16_t port_in_word(uint16_t port) {
    uint16_t ret;
    asm volatile("inw %w1, %w0" : "=a"(ret) : "Nd"(port) : "memory");
    return ret;
}

#endif

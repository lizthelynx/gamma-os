#include <stdint.h>
#include <stddef.h>

#define VGA_MEMORY 0xB8000
#define VGA_WIDTH 80
#define CURRENT_INDEX terminal_y * VGA_WIDTH + terminal_x

volatile uint16_t *terminal_buffer = (uint16_t *)VGA_MEMORY;
size_t terminal_y = 0;
size_t terminal_x = 0;

void putchar(char c) {
    terminal_buffer[CURRENT_INDEX] = c | 0x07 << 8;
    terminal_x++;
}

void puts(const char *str) {
    do
        putchar(*str);
    while(str++);
}

void kmain() {
    puts("Welcome to gammaOS!");
}

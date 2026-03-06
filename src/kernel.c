#include <stddef.h>

#define VIDEO_MEMORY 0xB8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

unsigned int cursor = 0;
char* video = (char*) VIDEO_MEMORY;

void put_char(char c, char color) {
    video[cursor * 2] = c;
    video[cursor * 2 + 1] = color;
    cursor++;

    if (cursor >= VGA_WIDTH * VGA_HEIGHT) {
        cursor = 0;
    }
}

void print(const char* str, char color) {
    for (size_t i = 0; str[i] != '\0'; i++) {
        put_char(str[i], color);
    }
}

void newline() {
    cursor += VGA_WIDTH - (cursor % VGA_WIDTH);
}

void clear_screen() {
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        video[i * 2] = ' ';
        video[i * 2 + 1] = 0x07;
    }
    cursor = 0;
}

void kmain() {
    clear_screen();

    print("Booting MyOS...", 0x0F);
    newline();

    print("Kernel loaded successfully.", 0x0A);
    newline();

    print("Running inside QEMU.", 0x0E);
    newline();

    while (1) {
        // halt CPU to save cycles
        __asm__("hlt");
    }
}
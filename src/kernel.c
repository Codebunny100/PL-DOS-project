#include <stddef.h>

#define VIDEO_MEMORY 0xB8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

unsigned int cursor = 0;
char* video = (char*) VIDEO_MEMORY;

// Forward declarations
void put_char(char c, char color);
void newline();
void print(const char* str, char color);
void clear_screen();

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
        if (str[i] == '\n') {
            newline();  // move cursor to next line
        } else {
            put_char(str[i], color);
        }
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
    clear_screen(); // wipes the screen at boot

    // Title banner
    print("PL-DOS v0.2\n", 0x0B);       // bright cyan
    print("================\n", 0x0F);   // white underline

    // First screen
    print("Kernel loaded successfully.\n", 0x0A); // bright green
    print("Copyright 2026 Poniek Labs\n", 0x0E); // bright yellow

    // Keyboard input placeholder
    print("Press any key to continue...\n", 0x0F); // white

    while (1) {
        __asm__("hlt"); // idle CPU
    }
}
#include "../include/chip8.h"
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

static void draw(const chip8_t *cpu);

int main(const int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>.ch8\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "rb");
    if (!f) {
        fprintf(stderr, "Can't open file %s\n", argv[1]);
        return 1;
    }

    uint8_t buffer[C8VM_MAX_ROM_SIZE];
    const size_t bytes_read = fread(buffer, sizeof(uint8_t), C8VM_MAX_ROM_SIZE, f);
    fclose(f);
    printf("Bytes: %zu\n", bytes_read);

    chip8_t cpu;
    chip8_init(&cpu, (uint32_t)time(NULL));
    if (!chip8_load_rom(&cpu, buffer, bytes_read)) {
        fprintf(stderr, "Can't load rom\n");
        return 1;
    }

    for (size_t i = 0; i < 50 ; i++) {
        chip8_cycle(&cpu);
        if (cpu.draw_flag) {
            draw(&cpu);
            cpu.draw_flag = false;
        }
    }

    return 0;
}

void draw(const chip8_t *cpu) {
    printf("==================================================");
    puts("==================================================");
    for (size_t y = 0; y < C8VM_DISPLAY_HEIGHT; y++) {
        for (size_t x = 0; x < C8VM_DISPLAY_WIDTH; x++) {
            if (cpu->display[y][x] != 0) printf("%2s", "##");
            else printf("%2s", "  ");
        }
        printf("\n");
    }
    printf("==================================================");
    puts("==================================================");
}

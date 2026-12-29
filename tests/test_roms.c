#define C8VM_ARGC_ROM 2
#define C8VM_ARGC_ROM_HASH 3
#define C8VM_SEED 0x06042004U
#define C8VM_CYCLES_MAX 3000
#define C8VM_FNV_1A_OFFSET 0x811C9DC5U
#define C8VM_FNV_1A_PRIME 0x01000193U

#include "chip8.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

static void draw(const chip8_t *cpu);
static uint32_t hash_display(const chip8_t *);

int main(const int argc, char *argv[]) {
    if (argc != C8VM_ARGC_ROM || argc != C8VM_ARGC_ROM_HASH) {
        fprintf(stderr, "Usage 1: %s <filename_ROM>.ch8\n", argv[0]);
        fprintf(stderr, "Usage 2: %s <filename_ROM>.ch8 0x<HASH>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *f = fopen(argv[1], "rb");
    if (!f) {
        fprintf(stderr, "Could not open file for reading: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    chip8_t cpu;
    chip8_init(&cpu, C8VM_SEED);
    uint8_t buffer[C8VM_MAX_ROM_SIZE];
    const size_t bytes_read = fread(buffer, sizeof(uint8_t), C8VM_MAX_ROM_SIZE, f);
    fclose(f);
    if (!chip8_load_rom(&cpu, buffer, bytes_read)) {
        fprintf(stderr, "Could not load rom: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < C8VM_CYCLES_MAX; i++) {
        const uint16_t prev_pc = cpu.PC;
        chip8_cycle(&cpu);
        if (cpu.PC == prev_pc) break;
    }

    const uint32_t actual_hash = hash_display(&cpu);

    if (argc == C8VM_ARGC_ROM) {
        draw(&cpu);
        printf("Golden hash: 0x%08X\n", (unsigned int)actual_hash);
        return EXIT_SUCCESS;
    }

    char *end_ptr = NULL;
    const unsigned long parsed = strtoul(argv[2], &end_ptr, 16);
    if (end_ptr == argv[2] || *end_ptr != '\0') {
        fprintf(stderr, "ERROR: Invalid hash format '%s'\n", argv[2]);
        return EXIT_FAILURE;
    }

    const uint32_t expected_hash = (uint32_t)parsed;
    if (actual_hash != expected_hash) {
        fprintf(stderr, "FAIL: Framebuffer mismatch (expected 0x%08X, got 0x%08X)\n",
                (unsigned int) expected_hash,
                (unsigned int) actual_hash);
        draw(&cpu);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

void draw(const chip8_t *cpu) {
    puts("==================================================");
    for (size_t y = 0; y < C8VM_DISPLAY_HEIGHT; y++) {
        for (size_t x = 0; x < C8VM_DISPLAY_WIDTH; x++) {
            if (cpu->display[y][x] != 0) printf("%2s", "##");
            else printf("%2s", "  ");
        }
        printf("\n");
    }
    puts("==================================================");
}

static uint32_t hash_display(const chip8_t *const cpu) {
    uint32_t hash = C8VM_FNV_1A_OFFSET;

    for (size_t y = 0; y < C8VM_DISPLAY_HEIGHT; y++) {
        for (size_t x = 0; x < C8VM_DISPLAY_WIDTH; x++) {
            hash ^= (uint32_t)cpu->display[y][x];
            hash *= C8VM_FNV_1A_PRIME;
        }
    }

    return hash;
}

#define MEMORY_RESERVED 512

#include "chip8.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>

static const uint8_t FONT_SET[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80 // F
};

void chip8_init(chip8_t *cpu) {
    memset(cpu, 0, sizeof(chip8_t));
    cpu->PC = 0x200;
    memcpy(&cpu->memory[0x050], FONT_SET, sizeof(FONT_SET));
    srand((uint32_t) time(NULL));
}

bool chip8_load_rom(chip8_t *cpu, const uint8_t *rom_data, size_t rom_size) {
    if (rom_size > MEMORY_SIZE - MEMORY_RESERVED) {
        return false;
    }

    memcpy(&cpu->memory[0x200], rom_data, rom_size);
    return true;
}

void chip8_cycle(chip8_t *cpu) {
    if (cpu->PC + 1 >= MEMORY_SIZE) return;

    const uint16_t opcode = (cpu->memory[cpu->PC] << 8) | cpu->memory[cpu->PC + 1];
    cpu->PC += 2;

    const uint8_t x = (opcode & 0x0F00) >> 8;
    const uint8_t y = (opcode & 0x00F0) >> 4;
    const uint8_t n = opcode & 0x000F;
    const uint8_t kk = opcode & 0x00FF;
    const uint16_t nnn = opcode & 0x0FFF;
    uint8_t flag;

    switch (opcode & 0xF000) {
        case 0x0000:
            switch (kk) {
                case 0xE0:
                    memset(cpu->display, 0, sizeof(cpu->display));
                    break;
                case 0xEE:
                    if (cpu->SP > 0) cpu->PC = cpu->stack[--cpu->SP];
                    break;
                default: break;
            }
            break;

        case 0x1000:
            cpu->PC = nnn;
            break;

        case 0x2000:
            if (cpu->SP < STACK_SIZE) {
                cpu->stack[cpu->SP++] = cpu->PC;
                cpu->PC = nnn;
            }
            break;

        case 0x3000:
            if (cpu->V[x] == kk) cpu->PC += 2;
            break;

        case 0x4000:
            if (cpu->V[x] != kk) cpu->PC += 2;
            break;

        case 0x5000:
            if (cpu->V[x] == cpu->V[y]) cpu->PC += 2;
            break;

        case 0x6000:
            cpu->V[x] = kk;
            break;

        case 0x7000:
            cpu->V[x] += kk;
            break;

        case 0x8000:
            switch (n) {
                case 0x00:
                    cpu->V[x] = cpu->V[y];
                    break;
                case 0x01:
                    cpu->V[x] |= cpu->V[y];
                    break;
                case 0x02:
                    cpu->V[x] &= cpu->V[y];
                    break;
                case 0x03:
                    cpu->V[x] ^= cpu->V[y];
                    break;
                case 0x04:
                    flag = (uint16_t) cpu->V[x] + (uint16_t) cpu->V[y] > 0xFF ? 1 : 0;
                    cpu->V[x] += cpu->V[y];
                    cpu->V[0xF] = flag;
                    break;
                case 0x05:
                    flag = cpu->V[x] >= cpu->V[y] ? 1 : 0;
                    cpu->V[x] -= cpu->V[y];
                    cpu->V[0xF] = flag;
                    break;
                case 0x06:
                    flag = (cpu->V[x] & 0x01) > 0 ? 1 : 0;
                    cpu->V[x] >>= 1;
                    cpu->V[0xF] = flag;
                    break;
                case 0x07:
                    flag = cpu->V[x] <= cpu->V[y] ? 1 : 0;
                    cpu->V[x] = cpu->V[y] - cpu->V[x];
                    cpu->V[0xF] = flag;
                    break;
                case 0x0E:
                    flag = (cpu->V[x] & 0x80) > 0 ? 1 : 0;
                    cpu->V[x] <<= 1;
                    cpu->V[0xF] = flag;
                    break;
                default:
                    break;
            }
            break;

        case 0x9000:
            if (cpu->V[x] != cpu->V[y]) cpu->PC += 2;
            break;

        case 0xA000:
            cpu->I = nnn;
            break;

        case 0xB000:
            cpu->PC = nnn + cpu->V[0x0];
            break;

        case 0xC000:
            cpu->V[x] = (uint8_t) (rand() & 0xFF) & kk;
            break;

        case 0xD000:
            break;

        case 0xE000:
            switch (kk) {
                case 0x9E:
                    if (cpu->keypad[(cpu->V[x] & 0x0F)]) cpu->PC += 2;
                    break;
                case 0xA1:
                    if (!cpu->keypad[(cpu->V[x] & 0x0F)]) cpu->PC += 2;
                    break;
                default:
                    break;
            }
            break;

        case 0xF000:
            switch (kk) {
                case 0x07:
                    cpu->V[x] = cpu->DT;
                    break;
                case 0x0A:
                    for (size_t i = 0ULL; i < KEYPAD_SIZE; i++) {
                        if (cpu->keypad[i]) cpu->V[x] = i;
                    }
                    break;

                case 0x15:
                    cpu->DT = cpu->V[x];
                    break;

                case 0x18:
                    cpu->ST = cpu->V[x];
                    break;

                case 0x1E:
                    cpu->I += cpu->V[x];
                    break;

                case 0x29:
                    if (cpu->V[x] <= 0x0F) cpu->I = 0x050 + cpu->V[x] * 5;
                    break;

                case 0x33:
                    if (cpu->I + 2 >= MEMORY_SIZE) break;
                    cpu->memory[cpu->I] = cpu->V[x] / 100;
                    cpu->memory[cpu->I + 1] = cpu->V[x] % 100 / 10;
                    cpu->memory[cpu->I + 2] = cpu->V[x] % 10;
                    break;

                case 0x55:
                    for (size_t i = 0; i <= x && cpu->I + i < MEMORY_SIZE; i++) {
                        cpu->memory[cpu->I + i] = cpu->V[i];
                    }
                    break;

                case 0x65:
                    for (size_t i = 0; i <= x && cpu->I + i < MEMORY_SIZE; i++) {
                        cpu->V[i] = cpu->memory[cpu->I + i];
                    }
                    break;
                default:
                    break;
            }
            break;

        default:
            break;
    }
}

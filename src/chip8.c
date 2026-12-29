#define C8VM_FONT_SET_SIZE 80U
#define C8VM_PROGRAM_START 0x0200
#define C8VM_FONT_START 0x050
#define C8VM_DEFAULT_SEED 0x06042004

#include "../include/chip8.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static const uint8_t FONT_SET[C8VM_FONT_SET_SIZE] = {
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

static uint8_t chip8_rand_byte(chip8_t *const cpu) {
    uint32_t byte = cpu->rng_state;
    byte ^= byte << 13;
    byte ^= byte >> 17;
    byte ^= byte << 5;
    cpu->rng_state = byte;

    return (uint8_t)byte;
}

void chip8_init(chip8_t *const cpu, uint32_t seed) {
    if (cpu == NULL) return;

    memset(cpu, 0, sizeof(chip8_t));
    cpu->PC = C8VM_PROGRAM_START;
    memcpy(&cpu->memory[C8VM_FONT_START], FONT_SET, C8VM_FONT_SET_SIZE);

    if (seed == 0) seed = C8VM_DEFAULT_SEED;
    cpu->rng_state = seed;
}

bool chip8_load_rom(chip8_t *const cpu, const uint8_t *const rom_data, const size_t rom_size) {
    if (cpu == NULL || rom_data == NULL || rom_size == 0 || rom_size > C8VM_MAX_ROM_SIZE) return false;

    memcpy(&cpu->memory[0x200], rom_data, rom_size);

    return true;
}

void chip8_cycle(chip8_t *const cpu) {
    if (cpu == NULL || cpu->PC + 1 >= C8VM_MEMORY_SIZE) return;

    const uint32_t opcode32 = ((uint32_t)cpu->memory[cpu->PC] << 8U) | (uint32_t)cpu->memory[cpu->PC + 1];
    const uint16_t opcode = (uint16_t)opcode32;
    cpu->PC += 2;

    const uint8_t x = (opcode & 0x0F00) >> 8;
    const uint8_t y = (opcode & 0x00F0) >> 4;
    const uint8_t n = opcode & 0x000F;
    const uint8_t kk = opcode & 0x00FF;
    const uint16_t nnn = opcode & 0x0FFF;
    uint8_t flag;
    bool key_pressed = false;

    switch (opcode & 0xF000) {
        case 0x0000:
            switch (kk) {
                case 0xE0:
                    memset(cpu->display, 0, sizeof(cpu->display));
                    cpu->draw_flag = true;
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
            if (cpu->SP < C8VM_STACK_SIZE) {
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
            cpu->V[x] = chip8_rand_byte(cpu) & kk;
            break;

        case 0xD000: {
            cpu->V[0xF] = 0;
            const uint8_t start_x = cpu->V[x] % C8VM_DISPLAY_WIDTH;
            const uint8_t start_y = cpu->V[y] % C8VM_DISPLAY_HEIGHT;
            for (uint8_t row = 0; row < n; row++) {
                if (cpu->I + row >= C8VM_MEMORY_SIZE) continue;
                const uint8_t sprite = cpu->memory[cpu->I + row];
                const uint8_t py = start_y + row;
                if (py >= C8VM_DISPLAY_HEIGHT) continue;
                for (uint8_t col = 0; col < 8; col++) {
                    const uint8_t px = start_x + col;
                    if (px >= C8VM_DISPLAY_WIDTH) continue;
                    const uint8_t sprite_pixel = (sprite & (0x80 >> col)) != 0;
                    if (!sprite_pixel) continue;
                    if (cpu->display[py][px]) cpu->V[0xF] = 1;
                    cpu->display[py][px] ^= 1;
                }
            }
            cpu->draw_flag = true;
            break;
        }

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
                    for (uint8_t i = 0; i < C8VM_KEYPAD_SIZE; i++) {
                        if (cpu->keypad[i]) {
                            cpu->V[x] = i;
                            key_pressed = true;
                            break;
                        }
                    }
                    if (!key_pressed) cpu->PC -= 2;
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
                    cpu->I = C8VM_FONT_START + (cpu->V[x] & 0x0F) * 5;
                    break;

                case 0x33:
                    if (cpu->I + 2 >= C8VM_MEMORY_SIZE) break;
                    cpu->memory[cpu->I] = cpu->V[x] / 100;
                    cpu->memory[cpu->I + 1] = cpu->V[x] % 100 / 10;
                    cpu->memory[cpu->I + 2] = cpu->V[x] % 10;
                    break;

                case 0x55:
                    for (uint8_t i = 0; i <= x && cpu->I + i < C8VM_MEMORY_SIZE; i++) {
                        cpu->memory[cpu->I + i] = cpu->V[i];
                    }
                    break;

                case 0x65:
                    for (uint8_t i = 0; i <= x && cpu->I + i < C8VM_MEMORY_SIZE; i++) {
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

void chip8_tick_timers(chip8_t *const cpu) {
    if (cpu == NULL) return;

    if (cpu->DT > 0) cpu->DT--;
    if (cpu->ST > 0) cpu->ST--;
}

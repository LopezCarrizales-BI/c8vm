#ifndef CHIP_8_CHIP_8_H
#define CHIP_8_CHIP_8_H

#define MEMORY_SIZE 4096
#define REGISTERS_SIZE 16
#define STACK_SIZE 16
#define DISPLAY_SIZE (64 * 32)
#define KEYPAD_SIZE 16

#include <stdint.h>
#include <stdbool.h>

typedef struct Chip8 {
    uint8_t memory[MEMORY_SIZE];
    uint8_t V[REGISTERS_SIZE];
    uint16_t I;
    uint16_t PC;
    uint16_t stack[STACK_SIZE];
    uint8_t SP;
    uint8_t DT;
    uint8_t ST;
    uint8_t display[DISPLAY_SIZE];
    bool keypad[KEYPAD_SIZE];
} chip8_t;

#endif //CHIP_8_CHIP_8_H

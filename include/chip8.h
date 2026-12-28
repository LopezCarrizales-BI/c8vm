#ifndef C8VM_CHIP_8_H
#define C8VM_CHIP_8_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define C8VM_MEMORY_SIZE 4096U
#define C8VM_MEMORY_RESERVED 512U
#define C8VM_MAX_ROM_SIZE (C8VM_MEMORY_SIZE - C8VM_MEMORY_RESERVED)
#define C8VM_REGISTERS_COUNT 16U
#define C8VM_STACK_SIZE 16U
#define C8VM_DISPLAY_WIDTH 64U
#define C8VM_DISPLAY_HEIGHT 32U
#define C8VM_KEYPAD_SIZE 16U

typedef struct {
    uint32_t rng_state;
    uint16_t stack[C8VM_STACK_SIZE];
    uint16_t I;
    uint16_t PC;
    uint8_t memory[C8VM_MEMORY_SIZE];
    uint8_t display[C8VM_DISPLAY_HEIGHT][C8VM_DISPLAY_WIDTH];
    uint8_t V[C8VM_REGISTERS_COUNT];
    bool keypad[C8VM_KEYPAD_SIZE];
    uint8_t SP;
    uint8_t DT;
    uint8_t ST;
    bool draw_flag;
} chip8_t;

/**
 * @brief Initializes the CHIP-8 state, loads the built-in fontset, and sets PC to 0x200.
 *
 * @param cpu Pointer to the CHIP-8 instance to initialize.
 * @param seed Non-zero initial seed for the PRNG (if 0, a default seed is used).
 */
void chip8_init(chip8_t *cpu, uint32_t seed);

/**
 * @brief Loads a ROM binary into CHIP-8 memory starting at address 0x200.
 *
 * @param cpu Pointer to the CHIP-8 instance.
 * @param rom_data Pointer to the raw ROM bytes.
 * @param rom_size Size of the ROM in bytes (must be > 0 and <= CHIP8_MAX_ROM_SIZE).
 * @return true if the ROM was loaded successfully, false otherwise.
 */
bool chip8_load_rom(chip8_t *cpu, const uint8_t *rom_data, size_t rom_size);

/**
 * @brief Executes a single fetch-decode-execute CPU cycle.
 *
 * @param cpu Pointer to the CHIP-8 instance.
 */
void chip8_cycle(chip8_t *cpu);

/**
 * @brief Decrements delay and sound timers when greater than zero (call at 60 Hz).
 *
 * @param cpu Pointer to the CHIP-8 instance.
 */
void chip8_tick_timers(chip8_t *cpu);

#ifdef __cplusplus
}
#endif

#endif //C8VM_CHIP_8_H

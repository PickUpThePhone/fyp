#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Initialize GPIOs from devicetree (app.overlay), set idle levels, and enable CE
int lmx2581_init(void);

// Write a 32-bit frame MSB-first, then LE latch
void lmx2581_write32(uint32_t word);

// Optional helpers to bracket a programming sequence (asserts busy pin if defined)
void lmx2581_program_begin(void);
void lmx2581_program_end(void);

void lmx2581_gpio_test(void);

// Optional: named registers for readability
typedef enum {
	LMX2581_R0 = 0,
	LMX2581_R1 = 1,
	LMX2581_R2 = 2,
	LMX2581_R3 = 3,
	LMX2581_R4 = 4,
	LMX2581_R5 = 5,
	LMX2581_R6 = 6,
	LMX2581_R7 = 7,
	LMX2581_R8 = 8,
	LMX2581_R9 = 9,
	LMX2581_R10 = 10,
	LMX2581_R11 = 11,
	LMX2581_R12 = 12,
	LMX2581_R13 = 13,
	LMX2581_R14 = 14,
	LMX2581_R15 = 15,
} lmx2581_reg_t;

#ifdef __cplusplus
}
#endif

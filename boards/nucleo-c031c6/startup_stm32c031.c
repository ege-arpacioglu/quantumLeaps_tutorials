/* Minimal startup code for STM32C031C6 (Cortex-M0+), GNU Arm toolchain.
 *
 * The Keil project of the course gets its startup code from the Keil device
 * pack. This file replaces it for the GNU build: it provides the vector
 * table and the reset handler that initializes .data and .bss and calls
 * main().
 *
 * Symbols _estack, _sidata, _sdata, _edata, _sbss and _ebss come from
 * stm32c031c6.ld.
 */
#include <stdint.h>

extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

int main(void);

void Reset_Handler(void);
void Default_Handler(void);

/* Core exception handlers. Each can be overridden by defining a function
 * with the same name elsewhere. */
void NMI_Handler(void)       __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)       __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)    __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)   __attribute__((weak, alias("Default_Handler")));

/* Number of device interrupt lines in the STM32C031 vector table. */
#define DEVICE_IRQ_COUNT 32U

typedef void (*vector_t)(void);

__attribute__((section(".isr_vector"), used))
static vector_t const vector_table[16U + DEVICE_IRQ_COUNT] = {
    (vector_t)&_estack,     /* initial stack pointer */
    Reset_Handler,
    NMI_Handler,
    HardFault_Handler,
    0, 0, 0, 0, 0, 0, 0,    /* reserved */
    SVC_Handler,
    0, 0,                   /* reserved */
    PendSV_Handler,
    SysTick_Handler,
    /* Device interrupts (IRQ0..IRQ31): not used in this lesson. */
    [16 ... (16 + DEVICE_IRQ_COUNT - 1U)] = Default_Handler,
};

void Reset_Handler(void) {
    /* copy initial values of .data from flash to RAM */
    uint32_t const *src = &_sidata;
    for (uint32_t *dst = &_sdata; dst < &_edata; ++dst) {
        *dst = *src;
        ++src;
    }

    /* clear .bss */
    for (uint32_t *dst = &_sbss; dst < &_ebss; ++dst) {
        *dst = 0U;
    }

    (void)main();

    for (;;) { /* main() must not return */
    }
}

void Default_Handler(void) {
    for (;;) { /* unexpected interrupt: stop here so a debugger can see it */
    }
}

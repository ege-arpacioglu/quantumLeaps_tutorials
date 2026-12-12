//=================================================================
// explanations.c -- READING COPY of lesson5/src/main.c, not compiled
//
// This file holds the same code as main.c with long explanations.
// It is NOT part of the build (lesson5/CMakeLists.txt compiles only
// src/main.c). Edit and run main.c; read this file when you want the
// longer version.
//=================================================================

//=================================================================
// Lesson 5: preprocessor and volatile -- blink LED LD4 on NUCLEO-C031C6
//
// What the program does:
//   1. switch on the clock of GPIO port A,
//   2. configure pin PA5 (the green user LED LD4) as an output,
//   3. turn the LED on and off forever, with a busy-wait delay.
//
// Register details: docs/stm32c0x1_ref-man.pdf (RCC and GPIO chapters).
//=================================================================

// The preprocessor pastes the text of the header here before compiling.
// After that, every register name is replaced by its definition, e.g.
//
//   GPIOA_BSRR_R = 0x20U;
//   becomes
//   (*((unsigned int *)(0x50000000U + 0x18U))) = 0x20U;
//
// read from the inside out:
//   0x50000000U + 0x18U  -> a plain number, 0x50000018 (address of BSRR)
//   (unsigned int *)     -> treat that number as a pointer to 32 bits
//   *( ... )             -> the 32-bit location at that address
//   = 0x20U              -> store 0x20 there: a write to the GPIO hardware
//
// Peripheral registers sit at fixed addresses (memory-mapped I/O), so
// writing to such an address controls the hardware instead of storing
// data in RAM. The 'U' suffix makes each constant unsigned, which avoids
// sign surprises with bit masks.
#include "stm32c031.h"

// NOTE:
// NUCLEO-C031C6 registers require using the binary operators
// such as '|', '&', and '~' that will be explained in the
// next lesson-06

int main(void) {

    // enable GPIOA clock port for the LED LD4
    //
    // Every peripheral is OFF after reset to save power. RCC (Reset and
    // Clock Control) register IOPENR has one clock-enable bit per GPIO
    // port; bit 0 is port A. Without this, the GPIOA writes below have
    // no effect.
    //
    // '|=' is a read-modify-write: read the register, OR in bit 0,
    // write it back. Bit 0 is set and all other bits stay as they were.
    RCC_IOPENR_R |= 0x01U;

    // NUCLEO-C031C6 board has user LED LD4 on GPIOA pin 5
    // set the LED pin as push-pull output, no pull-up, pull-down
    //
    // Each pin has its own field in each configuration register:
    //   MODER, OSPEEDR, PUPDR: 2 bits per pin -> pin 5 uses bits 11:10
    //   OTYPER:                1 bit  per pin -> pin 5 uses bit 5
    //
    //   MODER bits:  ... 13 12 | 11 10 | 9 8 ...
    //                    pin 6 | pin 5 | pin 4
    //   mask for pin 5: 0xC00 = 0b1100_0000_0000 (bits 11 and 10)
    //
    // Pattern used below: first CLEAR the field with '&= ~mask', then SET
    // the wanted value with '|= value'. Only pin 5's bits change; the
    // other 15 pins of port A are left untouched.

    // MODER bits 11:10 -> 00 (clear), then 01 = general-purpose output.
    // (After reset PA5 is 11 = analog mode: MODER resets to 0xEBFFFFFF.)
    GPIOA_MODER_R   &= ~0xC00U;
    GPIOA_MODER_R   |=  0x400U;

    // OTYPER bit 5 -> 0 = push-pull: the pin actively drives both high
    // and low (1 would be open-drain).
    GPIOA_OTYPER_R  &= ~0x020U;

    // OSPEEDR bits 11:10 -> 00 (clear), then 01 = low speed.
    // (00 very low, 01 low, 10 high, 11 very high.) Low speed is plenty
    // for an LED and makes less electrical noise.
    GPIOA_OSPEEDR_R &= ~0xC00U;
    GPIOA_OSPEEDR_R |=  0x400U;

    // PUPDR bits 11:10 -> 00 = no pull-up and no pull-down resistor.
    GPIOA_PUPDR_R   &= ~0xC00U;


    // There is no operating system to return to, so main() never ends.
    while (1) { // endless loop

        // BSRR (Bit Set/Reset Register):
        //   bits  0..15 : writing 1 SETS   pin 0..15 high
        //   bits 16..31 : writing 1 RESETS pin 0..15 low
        //   writing 0 to a bit does nothing
        // So a plain '=' (not '|=') changes only the pin we name, in one
        // single bus write: no read-modify-write that could be disturbed
        // between the read and the write.
        GPIOA_BSRR_R = 0x20U; // turn the LED on: bit 5 sets PA5 high

        // Busy-wait delay, so the blinking is slow enough to see
        // (roughly half a second per phase at the default 12 MHz clock;
        // measure it rather than trusting this estimate).
        //
        // 'volatile' is the main topic of this lesson: every read and
        // write of 'counter' must really happen in memory, in the order
        // written. Without it, an optimizing compiler sees a loop whose
        // result is never used and deletes it -- the LED would then
        // blink so fast that it looks permanently on, at half brightness.
        // ('int volatile' and 'volatile int' mean the same.)
        int volatile counter = 0;
        while (counter < 500000) {  // delay loop
            ++counter;
        }

        // bit 21 = 5 + 16 is the RESET bit of pin 5: 0x200000 = 1U << 21
        GPIOA_BSRR_R = 0x200000U;  // turn the LED off
        counter = 0;
        while (counter < 500000) {  // delay loop
            ++counter;
        }

    }
    //return 0; // unreachable code
}

// Something to try:
// The register macros in stm32c031.h do NOT use 'volatile'
// ((unsigned int *) instead of (unsigned int volatile *)). At -O0 that
// does not matter. Raise the optimization for this lesson (see
// lesson5/README.md) and look at the BSRR writes in lesson5.lst: can the
// compiler decide that writing "LED on" is pointless because "LED off"
// overwrites the same location later? Then add 'volatile' to the macros
// and compare. This is why real device headers declare every register
// volatile.
//
// To watch the configuration live: start the debugger, add
// GPIOA_MODER_R,t to the WATCH panel (binary format) and step over the
// configuration lines -- bits 11:10 go from 11 to 00 to 01.

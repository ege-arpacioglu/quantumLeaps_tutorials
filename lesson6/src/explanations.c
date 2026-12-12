//=================================================================
// explanations.c -- READING COPY of lesson6/src/main.c, not compiled
//
// This file holds the same code as main.c with long explanations.
// It is NOT part of the build (lesson6/CMakeLists.txt compiles only
// src/main.c). Edit and run main.c; read this file when you want the
// longer version.
//=================================================================

//=================================================================
// Lesson 6: bitwise operators -- blink LED LD4 on NUCLEO-C031C6
//
// What the program does:
//   1. (commented out) a set of bitwise-operator examples to step
//      through in the debugger,
//   2. switch on the clock of GPIO port A,
//   3. configure PA5 (LED LD4) and PA6 (optional external LED LD5)
//      as outputs,
//   4. turn LD5 on once, then blink LD4 forever.
//
// Compared with lesson 5, the "magic numbers" (0xC00U, 0x400U,
// 0x200000U, ...) are now built from the pin number with bitwise
// operators, so the code explains itself and works for any pin.
//
// Register details: docs/stm32c0x1_ref-man.pdf (RCC and GPIO chapters).
// Register names come from stm32c031.h (see lesson5/src/explanations.c
// for how those macros work).
//=================================================================
#include "stm32c031.h"

// Pin numbers instead of magic numbers. Every mask below is computed
// from these, so moving an LED to another pin means changing one line.

// LED marked "LD4" on the NUCLEO-C031C6 board
#define LD4_PIN  5U

// external LED to be inserted between GND (short leg) and
// D12 (longer leg) on the CN9 connector
// (D12 on the Arduino-style connector is pin PA6.)
#define LD5_PIN  6U

int main(void) {

/*
    // ---- Bitwise operators, to step through in the debugger ----
    // Remove the comment markers around this block in main.c to try it.
    // Add a,t  b,t  c,t  (binary) or a,x  c,x  (hex) to the WATCH panel.
    // Expected values are written next to each line.

    unsigned int a = 0x5A5A5A5A;   // 0101 1010 0101 1010 0101 1010 0101 1010
    unsigned int b = 0xDEADBEEF;   // 1101 1110 1010 1101 1011 1110 1110 1111
    unsigned int c;

    c = a | b;   // OR : 1 where EITHER bit is 1        -> 0xDEFFFEFF
    c = a & b;   // AND: 1 where BOTH bits are 1        -> 0x5A081A4A
    c = a ^ b;   // XOR: 1 where the bits DIFFER        -> 0x84F7E4B5
    c = ~b;      // NOT: every bit flipped              -> 0x21524110
    c = a << 1;  // left-shift by 1: bits move up, 0 enters at bit 0,
                 // the top bit falls off; same as *2   -> 0xB4B4B4B4
    c = a << 2;  // left-shift by 2: the top 2 bits fall off, so this
                 // is *4 only while nothing is lost    -> 0x69696968
    c = b >> 1;  // right-shift of an UNSIGNED value: 0 enters at the
                 // top (logical shift); same as /2     -> 0x6F56DF77
    c = b >> 3;  // /8, rounded down                    -> 0x1BD5B7DD

    int x = 1024;
    int y = -1024;   // in two's complement: 0xFFFFFC00
    int z;

    z = x >> 3;  // 1024 / 8                            -> 128
    z = y >> 3;  // right-shift of a NEGATIVE SIGNED value: GCC on Arm
                 // copies the sign bit into the top (arithmetic shift,
                 // ASRS instruction), so the result stays negative
                 //                                     -> -128 (0xFFFFFF80)
                 // The C standard leaves this case implementation-
                 // defined; prefer unsigned types for bit manipulation.

    // Open the Disassembly View while stepping: each operator becomes
    // one Thumb instruction -- ORRS, ANDS, EORS, MVNS, LSLS, LSRS, ASRS.
    // When this block is enabled the compiler warns that c and z are
    // "set but not used": expected, the values are only for the debugger.
*/

    // enable GPIOA clock port for the LEDs
    //
    // (1U << 0U) is a value with only bit 0 set (= 0x01): the GPIOA
    // clock-enable bit in RCC_IOPENR. '|=' sets that bit and leaves the
    // others unchanged (read-modify-write).
    RCC_IOPENR_R |= (1U << 0U);

    // NUCLEO-C031C6 board has LED LD4 on GPIOA pin LD4_PIN
    // and external LED LD5 on GPIO LD5_PIN
    // set the LED pins as push-pull output, no pull-up, pull-down
    //
    // Building masks from a pin number n:
    //   2-bit field of pin n (MODER, OSPEEDR, PUPDR): bits 2n+1 : 2n
    //     (3U << 2U*n)  -> both bits of the field set: the field MASK
    //     (1U << 2U*n)  -> value 01 in the field
    //   1-bit field of pin n (OTYPER, BSRR set):     bit n
    //     (1U << n)
    //   BSRR reset bit of pin n:                      bit n + 16
    //     (1U << (n + 16U))
    //
    // '*' binds tighter than '<<', so 3U << 2U*LD4_PIN means
    // 3U << (2U*5U) = 3U << 10.
    //
    //   expression              LD4 (pin 5)   LD5 (pin 6)
    //   (3U << 2U*n)            0x00000C00    0x00003000
    //   (1U << 2U*n)            0x00000400    0x00001000
    //   (1U << n)               0x00000020    0x00000040
    //   (1U << (n + 16U))       0x00200000    0x00400000
    //
    // Joining two masks with '|' handles both pins in one statement.
    // The pattern is the same as in lesson 5: CLEAR the field with
    // '&= ~mask', then SET the wanted value with '|= value'.

    // MODER: clear both 2-bit fields (mask 0x3C00), then set 01 = output
    GPIOA_MODER_R   &= ~((3U << 2U*LD4_PIN) | (3U << 2U*LD5_PIN));
    GPIOA_MODER_R   |=  ((1U << 2U*LD4_PIN) | (1U << 2U*LD5_PIN));

    // OTYPER: clear bits 5 and 6 (mask 0x60) -> push-pull outputs
    GPIOA_OTYPER_R  &= ~((1U <<    LD4_PIN) | (1U <<    LD5_PIN));

    // OSPEEDR: clear both fields, then set 01 = low speed
    GPIOA_OSPEEDR_R &= ~((3U << 2U*LD4_PIN) | (3U << 2U*LD5_PIN));
    GPIOA_OSPEEDR_R |=  ((1U << 2U*LD4_PIN) | (1U << 2U*LD5_PIN));

    // PUPDR: clear both fields -> 00 = no pull-up, no pull-down
    GPIOA_PUPDR_R   &= ~((3U << 2U*LD4_PIN) | (3U << 2U*LD5_PIN));

    // BSRR "set" bit of pin 6 (0x40): LD5 on, once, before the loop.
    // A plain '=' is enough: BSRR ignores bits written as 0.
    GPIOA_BSRR_R = (1U << LD5_PIN); // turn LD5 on

    while (1) { // endless loop
        GPIOA_BSRR_R = (1U << LD4_PIN); // turn LD4 on  (bit 5 = 0x20)

        // busy-wait delay; 'volatile' keeps the compiler from deleting
        // the loop (see lesson5/src/explanations.c)
        int volatile counter = 0;
        while (counter < 500000) {  // delay loop
            ++counter;
        }

        // reset bit of pin 5 is bit 5 + 16 = 21 (0x200000)
        GPIOA_BSRR_R = (1U << (LD4_PIN + 16U)); // turn LD4 off
        counter = 0;
        while (counter < 500000) {  // delay loop
            ++counter;
        }

    }
    //return 0; // unreachable code
}

// Something to try:
// - Compare lesson5.lst and lesson6.lst: the shifts and ORs above are
//   all computed by the compiler, so the constants in the machine code
//   are the same numbers lesson 5 wrote by hand (plus pin 6).
// - Change LD4_PIN to another pin, rebuild, and look at how every mask
//   changes with it.
// - Add GPIOA_MODER_R,t to the WATCH panel and step over the two MODER
//   lines: bits 13:10 go from 1111 to 0000 to 0101.

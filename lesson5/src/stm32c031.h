//=================================================================
// This header file for STM32C031 MCU contains only the facilities
// used in the projects for the "Modern Embedded Programming" video
// course. This file is NOT intended to be complete.
//
// Register addresses are written as peripheral base address plus
// register offset, as listed in the STM32C0x1 reference manual
// (docs/stm32c0x1_ref-man.pdf): memory map, RCC and GPIO register maps.
//==================================================================

#ifndef STM32C031_H__
#define STM32C031_H__

// Each peripheral starts at a BASE address; each of its registers sits
// at a fixed OFFSET from that base:
//
//   register        base          offset   address
//   RCC_IOPENR      0x40021000  + 0x34   = 0x40021034
//   GPIOA_MODER     0x50000000  + 0x00   = 0x50000000
//   GPIOA_OTYPER    0x50000000  + 0x04   = 0x50000004
//   GPIOA_OSPEEDR   0x50000000  + 0x08   = 0x50000008
//   GPIOA_PUPDR     0x50000000  + 0x0C   = 0x5000000C
//   GPIOA_BSRR      0x50000000  + 0x18   = 0x50000018
//
// Anatomy of a register macro, from the inside out:
//   (GPIOA_BASE + 0x18U)     a plain number: the register's address
//   (unsigned int *)( ... )  treat it as a pointer to 32 bits
//   *( ... )                 the 32-bit location at that address
//
// Two things to watch:
// - The base is a plain NUMBER, not a pointer. Adding 0x18 to a number
//   adds 0x18 bytes; adding 0x18 to an 'unsigned int *' would move
//   0x18 * 4 bytes, because pointer arithmetic counts whole elements.
// - Keep the parentheses around (BASE + offset): the preprocessor only
//   pastes text, so without them the cast would bind to the base alone.
//
// The compiler adds base + offset at build time: the generated code is
// the same as with the full addresses (compare lesson5.lst).

// peripheral base addresses (plain numbers, not pointers, so that
// adding an offset adds bytes)
#define RCC_BASE        0x40021000U
#define GPIOA_BASE      0x50000000U

// RCC registers
#define RCC_IOPENR_R    (*((unsigned int *)(RCC_BASE   + 0x34U)))

// GPIOA registers
#define GPIOA_MODER_R   (*((unsigned int *)(GPIOA_BASE + 0x00U)))
#define GPIOA_OTYPER_R  (*((unsigned int *)(GPIOA_BASE + 0x04U)))
#define GPIOA_OSPEEDR_R (*((unsigned int *)(GPIOA_BASE + 0x08U)))
#define GPIOA_PUPDR_R   (*((unsigned int *)(GPIOA_BASE + 0x0CU)))
#define GPIOA_BSRR_R    (*((unsigned int *)(GPIOA_BASE + 0x18U)))

#endif // STM32C031_H__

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

/* Linker script for STM32C031C6 (NUCLEO-C031C6), GNU Arm toolchain.
 *
 * Memory map (STM32C031C6 datasheet):
 *   Flash: 32 KiB at 0x08000000
 *   SRAM : 12 KiB at 0x20000000
 *
 * The stack starts at the top of SRAM and grows down. There is no heap.
 */
ENTRY(Reset_Handler)

MEMORY {
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 32K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 12K
}

_estack = ORIGIN(RAM) + LENGTH(RAM);    /* initial stack pointer */

SECTIONS {
    .isr_vector : {             /* vector table must be first in flash */
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    .text : {                   /* code and read-only data */
        . = ALIGN(4);
        *(.text)
        *(.text*)
        *(.rodata)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    _sidata = LOADADDR(.data);  /* where the .data initial values are in flash */

    .data : {                   /* initialized variables, copied from flash */
        . = ALIGN(4);
        _sdata = .;
        *(.data)
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH

    .bss (NOLOAD) : {           /* zero-initialized variables */
        . = ALIGN(4);
        _sbss = .;
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    /DISCARD/ : {
        *(.ARM.exidx*)
        *(.ARM.attributes)
    }
}

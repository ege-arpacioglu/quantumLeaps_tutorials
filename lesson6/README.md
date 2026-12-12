# Lesson 6: bitwise operators (NUCLEO-C031C6)

Lesson 6 of the course: bitwise operators and blinking LD4. The course
provides it only as a Keil MDK project
(`../modern-embedded-programming-course/lesson-06/stm32c031-keil`), and Keil
does not run on macOS. Here it builds with GCC and CMake; see the
[top-level README](../README.md) for setup, build, flash and debug.

## Source

`src/main.c` and `src/stm32c031.h` are copied unchanged from
`lesson-06/stm32c031-keil/` of the course repository, commit
`24438678ec8c6240a9fd8de57afbcc8285d0306c` (tag 3.1.4). The course
repository is licensed under GNU AGPL v3.

Startup code and linker script come from `../boards/nucleo-c031c6/`.

- `src/main.c`: the file you edit and run.
- `src/explanations.c`: the same code with long explanations (bitwise
  examples with their expected results, how each mask is built from the
  pin number), for reading only. It is not compiled.

## What to expect on the board

- LD4 (green, PA5) blinks.
- LD5 is an optional external LED between D12 (PA6, long leg) and GND.

The bitwise-operator part of the lesson is the commented-out block at the
top of `main()`. Uncomment it to follow the video, then step through it with
the debugger (F5) and watch `c` and `z` in the Variables view.

## Registers used

Described in the reference manual
([../docs/stm32c0x1_ref-man.pdf](../docs/stm32c0x1_ref-man.pdf)):
`RCC_IOPENR`, `GPIOA_MODER`, `GPIOA_OTYPER`, `GPIOA_OSPEEDR`, `GPIOA_PUPDR`,
`GPIOA_BSRR`.

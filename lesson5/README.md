# Lesson 5: preprocessor and volatile (NUCLEO-C031C6)

Lesson 5 of the course: the C preprocessor (`#include`, `#define`) and the
`volatile` keyword, blinking LD4. The course provides it only as a Keil MDK
project (`../modern-embedded-programming-course/lesson-05/stm32c031-keil`).
Here it builds with GCC and CMake; see the [top-level README](../README.md)
and the [User Guide](../User_Guide.md) for build, flash and debug.

## Source

`src/main.c` and `src/stm32c031.h` are copied from
`lesson-05/stm32c031-keil/` of the course repository, commit
`24438678ec8c6240a9fd8de57afbcc8285d0306c` (tag 3.1.4). The course
repository is licensed under GNU AGPL v3.

- `src/main.c`: unchanged. This is the file you edit and run.
- `src/explanations.c`: the same code with long explanations, for
  reading only. It is not compiled.
- `src/stm32c031.h`: changed (2026-12-13). Each register address is now
  written as a peripheral base address plus the register's offset
  (`GPIOA_BASE + 0x18U` for BSRR, `RCC_BASE + 0x34U` for IOPENR) instead of
  a full address. The addresses are the same, and the built program is
  byte-for-byte identical to the course version.

Startup code and linker script come from `../boards/nucleo-c031c6/`.

## What to expect on the board

LD4 (green, PA5) blinks.

## Things to look at

- `stm32c031.h` turns register addresses into names with `#define`. Compare
  a line such as `GPIOA_BSRR_R = 0x20U;` in `main.c` with the same line in
  `build/nucleo-c031c6/lesson5/lesson5.lst` to see what the preprocessor and
  compiler made of it.
- `counter` is declared `int volatile`. The build uses `-O0` (no
  optimization). To see why `volatile` matters, raise the optimization for
  this lesson only by adding this line to `lesson5/CMakeLists.txt` (the last
  `-O` option wins):

  ```cmake
  target_compile_options(lesson5 PRIVATE -O2)
  ```

  Rebuild with and without `volatile` and compare the delay loop in the
  `.lst` file. Remove the line again afterwards.
- The register values (`0xC00U`, `0x400U`, …) are written as plain hex here;
  lesson 6 rewrites them with bitwise operators.

## Registers used

Described in the reference manual
([../docs/stm32c0x1_ref-man.pdf](../docs/stm32c0x1_ref-man.pdf)):
`RCC_IOPENR`, `GPIOA_MODER`, `GPIOA_OTYPER`, `GPIOA_OSPEEDR`, `GPIOA_PUPDR`,
`GPIOA_BSRR`.

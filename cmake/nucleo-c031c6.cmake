# Board support for NUCLEO-C031C6 (STM32C031C6, Cortex-M0+).
#
# add_nucleo_c031c6_executable(<target> <source>...)
#   Builds <target>.elf with the board's startup code and linker script,
#   then writes <target>.bin, <target>.hex, <target>.map and <target>.lst
#   (C source mixed with the generated assembly) next to it.

set(NUCLEO_C031C6_DIR "${CMAKE_CURRENT_LIST_DIR}/../boards/nucleo-c031c6")
get_filename_component(NUCLEO_C031C6_DIR "${NUCLEO_C031C6_DIR}" ABSOLUTE)

set(NUCLEO_C031C6_CPU_FLAGS -mcpu=cortex-m0plus -mthumb)

function(add_nucleo_c031c6_executable target)
    set(_ld "${NUCLEO_C031C6_DIR}/stm32c031c6.ld")

    add_executable(${target} ${ARGN} "${NUCLEO_C031C6_DIR}/startup_stm32c031.c")
    set_target_properties(${target} PROPERTIES
        SUFFIX ".elf"
        LINK_DEPENDS "${_ld}")

    # -O0 keeps every C statement in the generated code, as in the videos.
    target_compile_options(${target} PRIVATE
        ${NUCLEO_C031C6_CPU_FLAGS}
        -O0 -g3
        -Wall -Wextra
        -ffreestanding -ffunction-sections -fdata-sections)

    target_link_options(${target} PRIVATE
        ${NUCLEO_C031C6_CPU_FLAGS}
        "-T${_ld}"
        -nostdlib -nostartfiles
        -Wl,--gc-sections
        "-Wl,-Map=$<TARGET_FILE_DIR:${target}>/${target}.map")
    target_link_libraries(${target} PRIVATE gcc)

    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND "${CMAKE_OBJCOPY}" -O binary "$<TARGET_FILE:${target}>" "$<TARGET_FILE_DIR:${target}>/${target}.bin"
        COMMAND "${CMAKE_OBJCOPY}" -O ihex   "$<TARGET_FILE:${target}>" "$<TARGET_FILE_DIR:${target}>/${target}.hex"
        COMMAND "${CMAKE_OBJDUMP}" -d -S "$<TARGET_FILE:${target}>" > "$<TARGET_FILE_DIR:${target}>/${target}.lst"
        COMMAND "${ARM_SIZE}" "$<TARGET_FILE:${target}>"
        VERBATIM)
endfunction()

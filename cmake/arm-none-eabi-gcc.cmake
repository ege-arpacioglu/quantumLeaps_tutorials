# CMake toolchain file: GNU Arm Embedded toolchain (arm-none-eabi-gcc),
# bare-metal Cortex-M.
#
# The compiler is looked up in this order:
#   1. GCC_TOOLCHAIN_14_2_1, set by the Arm Environment Manager in VS Code
#      from vcpkg-configuration.json;
#   2. ARM_GCC_DIR, if you point it at a toolchain's bin/ folder yourself;
#   3. PATH.

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

# Bare metal: there is no OS to run test executables, so CMake's compiler
# checks build a static library instead of linking a program.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(_gcc_hints "")
if(DEFINED ENV{GCC_TOOLCHAIN_14_2_1})
    list(APPEND _gcc_hints "$ENV{GCC_TOOLCHAIN_14_2_1}")
endif()
if(DEFINED ENV{ARM_GCC_DIR})
    list(APPEND _gcc_hints "$ENV{ARM_GCC_DIR}")
endif()

find_program(ARM_GCC arm-none-eabi-gcc HINTS ${_gcc_hints} REQUIRED)
get_filename_component(_gcc_dir "${ARM_GCC}" DIRECTORY)

set(CMAKE_C_COMPILER   "${ARM_GCC}")
set(CMAKE_ASM_COMPILER "${ARM_GCC}")
find_program(CMAKE_OBJCOPY arm-none-eabi-objcopy HINTS "${_gcc_dir}" REQUIRED)
find_program(CMAKE_OBJDUMP arm-none-eabi-objdump HINTS "${_gcc_dir}" REQUIRED)
find_program(ARM_SIZE      arm-none-eabi-size    HINTS "${_gcc_dir}" REQUIRED)

# Search headers and libraries only in the target environment.
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)

# QuantumLeaps "Modern Embedded Systems Programming" — VS Code workspace

Lessons from Miro Samek's video course, built with the GNU Arm toolchain and
run on a **NUCLEO-C031C6** (STM32C031C6, Cortex-M0+) from VS Code. The same
setup works on macOS, Windows and Linux: the tools are listed in
`vcpkg-configuration.json` and VS Code downloads them.

## Layout

| Path | Contents |
| --- | --- |
| `lessonN/` | One folder per lesson: `src/`, `CMakeLists.txt`, `README.md` |
| `boards/nucleo-c031c6/` | Startup code and linker script shared by all lessons; `STM32C031.svd` (peripheral register descriptions for the debugger, from Keil.STM32C0xx_DFP 2.4.0, Apache-2.0, © STMicroelectronics) |
| `cmake/` | Toolchain file and the `add_nucleo_c031c6_executable()` helper |
| `docs/` | STM32C031C6 datasheet, STM32C0x1 reference manual, board document; `Claude_Working_Notes.md` (agreements and project state for Claude sessions) |
| `modern-embedded-programming-course/` | Local clone of the course repository (not tracked here, see `.gitignore`) |
| `build/` | Build output (not tracked) |

## One-time setup on a computer

1. Install VS Code and open **this folder** (the repository root).
2. Install the recommended extensions when VS Code offers them
   (`.vscode/extensions.json`): Arm Environment Manager, CMake Tools, C/C++,
   Arm CMSIS Debugger.
3. Arm Environment Manager reads `vcpkg-configuration.json` and downloads
   arm-none-eabi-gcc 14.2.1, CMake 4.4.0, Ninja 1.13.2 and pyOCD 0.46.1 into
   `~/.vcpkg`. No administrator password is needed.
4. Run the task **Install STM32C0 target support (once per computer)**
   (Terminal > Run Task). pyOCD downloads the Keil STM32C0xx device pack.

## Daily use

- **Build:** Cmd+Shift+B (Ctrl+Shift+B on Windows/Linux), or the Build button
  in the CMake Tools status bar.
- **Flash and run:** Terminal > Run Task > **Flash and run**.
- **Debug:** Run and Debug → **Debug on NUCLEO-C031C6** (F5). Builds, flashes, and stops at
  `main()`; then step through the code and watch registers and variables.

When there is more than one lesson, pick the lesson to flash or debug with
CMake Tools: "Set Launch/Debug Target".

## Adding a lesson

1. Create `lessonN/src/` and put the lesson's sources there.
2. Add `lessonN/CMakeLists.txt`:
   `add_nucleo_c031c6_executable(lessonN src/main.c)`
3. Add `add_subdirectory(lessonN)` to the top-level `CMakeLists.txt`.

See [User_Guide.md](User_Guide.md) for the full guide (debugger views, shortcuts, troubleshooting).

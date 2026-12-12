---
title: Claude Working Notes
tags: [claude, memory, workflow, quantumleaps]
updated: 2026-12-13
---

# 🧠 Claude Working Notes

> [!abstract] Purpose
> Claude's memory lives on one computer (`~/.claude/…`) and does not move with this repository. This file holds the same agreements and project state **inside the repository**, so that a Claude session on any computer can continue from where the last one stopped.
>
> `CLAUDE.md` in the repository root tells Claude to read this file at the start of every session.

---

## 1. Agreements with the user

### 1.1 Purpose of the series: the user learns by doing
- The course is Miro Samek's *Modern Embedded Systems Programming*. It is for **the user to learn**.
- **The user** writes the lesson code, builds it, flashes the board, and inspects the results, step by step in VS Code.
- **Claude** sets up and repairs the environment (toolchain, CMake, VS Code tasks and debug settings), explains, answers questions, and gives hints.
- Claude does **not** write the user's code, run their builds, flash the board, or do the analysis for them, unless the user asks for that specific thing.

### 1.2 VS Code is the main workflow
- Everything happens in VS Code: write, build, **flash**, debug, on any computer.
- Never leave a step that only works from a separate terminal or IDE (Keil, STM32CubeIDE).
- The tools are listed in `vcpkg-configuration.json`, so every computer installs the same versions.

### 1.3 Main learning flow (per lesson)
**Claude prepares** `lessonN/src/`:
- `main.c`: the course's code as it is, short comments only.
- `explanations.c`: the same code with long explanations in comments. It covers register bit fields, how masks are built, expected values, which instructions the code becomes, and things to try. It is for reading only, and it is **not compiled** (not listed in `lessonN/CMakeLists.txt`).
- `CMakeLists.txt`, `README.md`, and the lesson's header, plus `add_subdirectory(lessonN)` in the top-level `CMakeLists.txt`.

**The user then**:
1. empties `main.c`, keeping the file, because CMake lists it and a missing file breaks configure;
2. rebuilds it from scratch with `explanations.c` open beside it;
3. builds, flashes and debugs it in VS Code;
4. compares the result with the course original (`modern-embedded-programming-course/lesson-NN/stm32c031-keil/main.c`) and with the `.lst` output.

**Rules for Claude when adding a lesson:**
- Long explanations go in `explanations.c`, never in `main.c`.
- The code in `explanations.c` must be statement-for-statement identical to the course's `main.c`. Check it with a comment-stripped diff.
- `explanations.c` must compile on its own (`arm-none-eabi-gcc … -fsyntax-only`), so VS Code shows no problems.
- Compute expected values (bitwise results, masks) with a script, never by hand.
- Do not write the user's reconstruction; give hints when asked.

### 1.4 Language (observed, not a stated rule)
- The user writes in Turkish or English. Claude has answered in the language of each message.
- Notes, documentation and code comments have been written in English.

---

## 2. Project state (2026-12-13)

| Item | State |
| --- | --- |
| Board | NUCLEO-C031C6 (STM32C031C6, Cortex-M0+), on-board ST-LINK (V2J46M32). Shows up as drive `NOD_C031C6`. |
| Lessons set up | `lesson5` (preprocessor, `volatile`), `lesson6` (bitwise operators) |
| lesson5 header | `stm32c031.h` rewritten by user request as base + offset (`GPIOA_BASE + 0x18U`). The built program is byte-for-byte identical to the course version. |
| Build | Verified: both lessons build with no warnings. |
| Debug in VS Code | Working (confirmed by the user on 2026-12-12). |
| Git | No commits yet as of 2026-12-13. Remote: the user's GitHub repository `quantumLeaps_tutorials`. |

### Next step
The user reconstructs lesson 5 and lesson 6 `main.c` from `explanations.c`. When they ask for the next lesson, add it with the flow in 1.3.

---

## 3. Environment facts worth knowing

### Tools (installed by Arm Environment Manager from `vcpkg-configuration.json`)
| Tool | Version | Notes |
| --- | --- | --- |
| arm-none-eabi-gcc | 14.2.1 | Chosen over 15.x because 15.3.2 has no Intel-Mac build. The toolchain file finds it via `GCC_TOOLCHAIN_14_2_1`, `ARM_GCC_DIR`, or `PATH`. |
| CMake / Ninja | 4.4.0 / 1.13.2 | Preset `nucleo-c031c6`, build directory `build/nucleo-c031c6/` |
| pyOCD | 0.46.1 | The CMSIS Debugger uses its own bundled pyOCD (0.47) when `target.server` is `pyocd`. |

On macOS the artifacts land in `~/.vcpkg/artifacts/<hash>/…`.

### Once per new computer
1. Open the repository root in VS Code and install the recommended extensions.
2. Let Arm Environment Manager download the tools.
3. Run the task **Install STM32C0 target support (once per computer)**: `pyocd pack install stm32c031c6`.
4. Clone the course for reference. It is git-ignored, so it does not come with this repository:
   ```bash
   git clone https://github.com/QuantumLeaps/modern-embedded-programming-course.git
   ```

### Debugger (lessons learned)
- **Cortex-Debug does not work** with current pyOCD. Cortex-Debug 1.12.1 waits for "GDB server *started* on port", but pyOCD prints "GDB server *listening* on port", so the launch always times out. Do not go back to it.
- **Arm CMSIS Debugger works** (debug type `gdbtarget`, see `.vscode/launch.json`). The user's working settings: fixed port `"port": "50000"` together with `serverParameters` `--port 50000`. With both set, the adapter does not need to match the port message.
- `.vscode/launch.json` has `"verbose": true` and `"logFile": "${workspaceFolder}/build/debug-adapter.log"`. When debugging fails, read that log first.
- Peripheral register view: `definitionPath` points to `boards/nucleo-c031c6/STM32C031.svd`, from Keil.STM32C0xx_DFP 2.4.0, Apache-2.0.
- pyOCD target name: `stm32c031c6tx`.
- Flashing or debugging the board writes to its flash, so ask the user before doing it.

### Other
- Claude cannot take screenshots of VS Code until the Claude app is given macOS Screen Recording and Accessibility permission. Read VS Code's logs instead (`~/Library/Application Support/Code/logs/<latest>/window*/`).
- On macOS the F-keys need **fn** (fn+F5 to debug). F11 is taken by "Show Desktop".

---

## 4. Keeping this file current
When an agreement changes or a lesson is added, update this file in the same session. Update `updated:` at the top, sections 1–2 as needed, and Claude's local memory to match.

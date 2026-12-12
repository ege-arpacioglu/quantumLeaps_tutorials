---
title: User Guide
aliases: [QuantumLeaps User Guide, Course Workspace Guide]
tags: [embedded, stm32, nucleo-c031c6, vscode, quantumleaps]
board: NUCLEO-C031C6 (STM32C031C6, Arm Cortex-M0+)
course: Modern Embedded Systems Programming (Miro Samek, Quantum Leaps)
updated: 2026-12-12
---

# 🧭 User Guide — Modern Embedded Programming in VS Code

> [!abstract] What this is
> A workspace for following Miro Samek's **Modern Embedded Systems Programming** course on a **NUCLEO-C031C6** board, entirely from **VS Code**: write the code, build it, load it into the board, and step through it in the debugger, the way the videos do in Keil or IAR.
>
> The same folder works on macOS, Windows and Linux. The tools are listed in `vcpkg-configuration.json`, and VS Code downloads them itself.

> [!tip] The idea
> **You** write and run the lessons. The environment only takes care of the toolchain, the build and the debugger.

---

## 📁 Folder layout

| Path | What is inside |
| --- | --- |
| `lessonN/` | One folder per lesson: `src/main.c`, `CMakeLists.txt`, `README.md` |
| `boards/nucleo-c031c6/` | Startup code, linker script and `STM32C031.svd` (register map for the debugger), shared by all lessons |
| `cmake/` | Toolchain file and the `add_nucleo_c031c6_executable()` helper |
| `docs/` | Datasheet, reference manual, board document |
| `modern-embedded-programming-course/` | Local copy of the course repository, for reference (not tracked by git) |
| `build/` | Build output (not tracked by git) |
| `.vscode/` | Build task, flash task, debug configuration, recommended extensions |

### 📚 Documents

- [STM32C031C6 datasheet](docs/stm32c031c6.pdf): pins, memory sizes, electrical data
- [STM32C0x1 reference manual](docs/stm32c0x1_ref-man.pdf): every peripheral register (RCC, GPIO, …)
- [NUCLEO-C031C6 board document](docs/stm32-nucleo-c031c6-board.pdf)
- [Claude Working Notes](docs/Claude_Working_Notes.md): the agreements and project state Claude reads at the start of each session (via `CLAUDE.md`), so work continues on any computer

---

## 🛠️ One-time setup on a computer

> [!example] Step by step
> 1. Install **VS Code** and open **this folder** (the repository root, not a lesson folder).
> 2. When VS Code offers the **recommended extensions**, install them:
>    - Arm Environment Manager
>    - CMake Tools
>    - C/C++
>    - Arm CMSIS Debugger
> 3. **Arm Environment Manager** reads `vcpkg-configuration.json` and downloads the tools into `~/.vcpkg`. No administrator password is needed:
>    - arm-none-eabi-gcc 14.2.1
>    - CMake 4.4.0
>    - Ninja 1.13.2
>    - pyOCD 0.46.1
> 4. If **CMake Tools** asks for a preset, choose **NUCLEO-C031C6 (GCC, Debug)**.
> 5. Plug in the board, then run **Terminal → Run Task → Install STM32C0 target support (once per computer)**. This teaches pyOCD about the STM32C031.

> [!check] Already done on this Mac
> The tools and the STM32C0 target support are installed here. Steps 3 and 5 are only needed on a new computer.

---

## 🔁 Daily workflow

```mermaid
flowchart LR
    A[✍️ Write<br/>lessonN/src/main.c] --> B[🔨 Build<br/>Cmd+Shift+B]
    B --> C[🔍 Inspect<br/>.lst / .map]
    B --> D[⚡ Flash and run<br/>Run Task]
    B --> E[🐞 Debug<br/>Run and Debug ▶]
    E --> A
```

### 1. ✍️ Write
Open `lessonN/src/main.c` and type along with the video.

> [!note] The course's own code
> The original files are in `modern-embedded-programming-course/lesson-NN/stm32c031-keil/`. Use them to compare, not to copy.

### 2. 🔨 Build
- **Cmd+Shift+B** (Ctrl+Shift+B on Windows/Linux), or the **Build** button in the status bar.
- Errors and warnings appear in the **Problems** panel.
- Output goes to `build/nucleo-c031c6/lessonN/`.

### 3. 🔍 Inspect the build output

| File | Use it to see |
| --- | --- |
| `lessonN.lst` | Your C code mixed with the machine instructions the compiler generated |
| `lessonN.map` | Where every function and variable was placed in flash and RAM |
| `lessonN.elf` | The program with debug information (used by the debugger) |
| `lessonN.bin` / `.hex` | The raw program image written to flash |

### 4. ⚡ Flash and run (no debugger)
**Terminal → Run Task → Flash and run**. This builds the program, loads it into the board, and lets it run.

### 5. 🐞 Debug
1. Open **Run and Debug**: **Cmd+Shift+D**, or the ▶🐞 icon on the left.
2. Choose **Debug on NUCLEO-C031C6** in the dropdown.
3. Press the green **▶**, or use **Run → Start Debugging**.

The program is built, loaded into the board, and stops at `main()`.

---

## 🎬 The debugger views from the videos

| In the video (Keil / IAR) | In VS Code |
| --- | --- |
| Step through C code | Debug toolbar: **Step Over**, **Step Into**, **Step Out** |
| Disassembly window, one instruction at a time | Right-click in the editor → **Open Disassembly View**. Stepping while it has focus moves one instruction. |
| CPU registers (R0–R15, SP, LR, PC, xPSR) | **Variables** panel → **Registers** |
| Memory window | **Memory Inspector**: right-click a variable → **Show in Memory Inspector**, or open it from the Command Palette and type an address such as `0x50000000` |
| Peripheral registers (RCC, GPIOA, …) | **Peripherals** panel in Run and Debug (uses `STM32C031.svd`) |
| Watch window | **Watch** panel, or **Live Watch** (updates while the program runs) |

### 🔢 Number formats

Add a format to any expression in **Watch** or **Live Watch**, with no space after the comma:

| Write | Shows |
| --- | --- |
| `c,x` | hexadecimal |
| `c,t` | binary: ideal for the bitwise-operator lessons |
| `c,d` | decimal |
| `c,z` | hexadecimal with leading zeros |

> [!tip] Switch the whole session to hex
> Right-click in the editor → **Set Global Output Radix to hexadecimal**.

---

## ⌨️ Keyboard shortcuts on macOS

> [!warning] F-keys on a Mac
> By default the F-keys control brightness, volume and so on. Hold **fn** to use them as F-keys, or turn on
> *System Settings → Keyboard → Keyboard Shortcuts → Function Keys → Use F1, F2, etc. keys as standard function keys*.
> **F11** is also macOS's "Show Desktop", so use the toolbar button for Step Into.

| Action | Shortcut | Toolbar |
| --- | --- | --- |
| Build | Cmd+Shift+B | Status-bar **Build** |
| Start debugging | fn+F5 | Run and Debug **▶** |
| Continue | fn+F5 | ▶ |
| Step Over | fn+F10 | ↷ |
| Step Into | fn+F11 *(may be taken by macOS)* | ↓ |
| Step Out | Shift+fn+F11 | ↑ |
| Stop | Shift+fn+F5 | ■ |
| Run and Debug view | Cmd+Shift+D | — |
| Command Palette | Cmd+Shift+P | — |

---

## 🎓 Lessons

| Lesson | Topic | Folder | Course source |
| --- | --- | --- | --- |
| 5 | Preprocessor and `volatile` | [lesson5](lesson5/README.md) | `lesson-05/stm32c031-keil` |
| 6 | Bitwise operators | [lesson6](lesson6/README.md) | `lesson-06/stm32c031-keil` |

> [!info] Two files per lesson
> - `lessonN/src/main.c`: **your working file**. Edit, build, flash and debug this one.
> - `lessonN/src/explanations.c`: the same code with long explanations. **Read-only reference**; it is not compiled, so changes there have no effect.

> [!tip] Choosing which lesson to build, flash or debug
> All lessons build together. To pick the one that **Flash and run** and **Debug on NUCLEO-C031C6** use:
> Command Palette (Cmd+Shift+P) → **CMake: Set Launch/Debug Target** → choose `lesson5` or `lesson6`.
> The status bar at the bottom shows the current target.

---

## ➕ Adding a new lesson

> [!example] Three steps
> 1. Create `lessonN/src/` and write `main.c` there. Copy `stm32c031.h` from the course's `lesson-NN/stm32c031-keil/` if the lesson uses it.
> 2. Create `lessonN/CMakeLists.txt`:
>    ```cmake
>    add_nucleo_c031c6_executable(lessonN src/main.c)
>    ```
> 3. Add this line to the top-level `CMakeLists.txt`:
>    ```cmake
>    add_subdirectory(lessonN)
>    ```
>
> Then pick the lesson to debug in **CMake Tools → Set Launch/Debug Target**.

---

## 🩺 Troubleshooting

> [!failure]- "Failed to launch PyOCD GDB Server: Timeout"
> This came from the old Cortex-Debug configuration. Cortex-Debug 1.12.1 waits for pyOCD to print "GDB server *started* on port", but current pyOCD prints "GDB server *listening* on port", so it always timed out.
> The debug configuration now uses the **Arm CMSIS Debugger**, which starts pyOCD on the fixed port 50000 and connects to it. Choose **Debug on NUCLEO-C031C6** in Run and Debug.

> [!failure]- "Port 50000 not available" / debugger cannot connect
> A pyOCD server from an earlier session is still running. Stop it in a terminal:
> ```bash
> killall pyocd
> ```

> [!failure]- `arm-none-eabi-gcc` or `pyocd` not found
> Arm Environment Manager has not activated the tools for this folder. Check its icon in the status bar, or run **Arm Environment Manager: Activate Environment** from the Command Palette. Make sure the repository root is the folder you opened.

> [!failure]- Board not found
> - Check the USB cable. The board shows up as a drive named `NOD_C031C6`.
> - On a new computer, run the task **Install STM32C0 target support** once.

> [!question]- Warnings like "variable 'c' set but not used"
> These are expected in the bitwise-operator lesson: the course code computes values only so you can look at them in the debugger. They do not stop the build.

---

## 🔗 Links

- Course videos: [Modern Embedded Systems Programming playlist](https://www.youtube.com/playlist?list=PLPW8O6W-1chwyTzI3BHwBLbGQoPFxPAPM)
- Course companion page: <https://www.state-machine.com/video-course>
- Course repository: <https://github.com/QuantumLeaps/modern-embedded-programming-course>
- Board page at ST: <https://www.st.com/en/evaluation-tools/nucleo-c031c6.html>

# Just Cause 1 - PS2 Controller Mod

## Build from Source (Visual Studio Code)

### Prerequisites
- Visual Studio Code: https://code.visualstudio.com/
- Windows SDK (for cl.exe compiler)

### Build Steps

1. **Open Visual Studio**
2. Go to `File` → `Open` → `Folder`
3. Select the `source` folder from this mod
4. VS will detect the CMakeLists.txt

Or create a new project:
1. `File` → `New` → `Project`
2. Select **Empty Project** (C++)
3. Name it `JustCauseController`
4. Add `JustCauseController.cpp` to the project

### Project Settings (Important!)

In Project Properties:

| Setting | Value |
|---------|-------|
| Configuration Type | DLL |
| Target Platform | x86 (32-bit) |
| Runtime Library | Multi-threaded (/MT) |
| Additional Include Directories | (leave empty) |
| Linker → Input → Additional Dependencies | winmm.lib |

### Build
1. Build → Build Solution
2. Output will be in `x86\Debug\` or `x86\Release\`
3. Rename `JustCauseController.dll` to `JustCauseController.asi`

### Install
1. Put `JustCauseController.asi` in your game folder
2. Or put in `scripts/` subfolder
3. Game must have ASI Loader installed (dinput8.dll)

### Controls (PS2 Layout)
- Left Stick: WASD movement
- Right Stick: Mouse aim
- X: E (enter/use)
- Circle: Space (jump)
- Triangle: T (turret)
- Square: F (grapple)
- L1: G (grenade)
- R1: Left Click (fire)
- L2: Shift (target)
- R2: R (reload)
- D-pad: 1-4 (weapons)
- Select: Tab (PDA)
- Start: Enter (pause)

Vehicle:
- R1: W (gas)
- L1: S (brake)
- Circle: Space (handbrake)
- X: F (parachute)
- Triangle: E (exit)
- Square: Click (fire)
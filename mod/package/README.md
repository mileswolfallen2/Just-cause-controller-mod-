# Just Cause 1 - PS2 Controller Mod

## What's This?
A native controller support mod that adds XInput controller support to Just Cause 1 PC, using the PS2 control layout.

## Installation

### 1. Get the ASI Loader (Required)
The widescreen fix already uses this - download from:
https://github.com/ThirteenAG/Ultimate-ASI-Loader

Extract to your game folder (where JustCause.exe is).

### 2. Install Controller Mod
Copy these files to your game folder:
- `dinput8.dll` (from ASI Loader - rename if needed)
- `scripts/JustCauseController.asi` (this mod)

### 3. Play
Your controller now works with PS2-style controls!

## PS2 Control Mapping

### On Foot
| Controller | Action |
|------------|--------|
| Left Stick | Move (WASD) |
| Right Stick | Aim (Mouse) |
| X (Cross) | Enter vehicle / Use |
| Circle | Jump |
| Triangle | Enter turret |
| Square | Grapple |
| L1 | Throw grenade |
| L2 | Switch target |
| R1 | Fire (Left Click) |
| R2 | Reload |
| D-pad | Switch weapons (1-4) |
| Select | PDA (Tab) |
| Start | Pause (Enter) |

### Vehicle
| Controller | Action |
|------------|--------|
| R1 | Gas (W) |
| L1 | Brake (S) |
| Circle | Handbrake (Space) |
| X | Exit to parachute |
| Triangle | Exit vehicle |
| Square | Fire weapons |

## How It Works
This mod uses the ASI plugin system (same as widescreen fix):
1. dinput8.dll loads at game start
2. It loads our .asi plugin
3. Plugin hooks XInput and maps controller → keyboard/mouse

## Source Code
See `source/JustCauseController.cpp` if you want to modify the mappings.

## Credits
- PS2 control mapping from Just Cause PS2 manual
- ASI Loader by ThirteenAG
// Just Cause 1 - PS2 Controller ASI Mod
// Compile to .asi file and drop in game folder

#include <windows.h>
#include <xinput.h>
#include <stdio.h>
#include <atomic>

#pragma comment(lib, "xinput9_1_0.lib")

// XInput function typedefs
typedef DWORD(WINAPI* XInputGetState_t)(DWORD, XINPUT_STATE*);
typedef DWORD(WINAPI* XInputSetState_t)(DWORD, XINPUT_GAMEPAD*);

XInputGetState_t origGetState = nullptr;
XInputSetState_t origSetState = nullptr;

// File for logging
FILE* logFile = nullptr;

// Key simulation
void PressKey(BYTE vk) {
    keybd_event(vk, 0, 0, 0);
}

void ReleaseKey(BYTE vk) {
    keybd_event(vk, 0, KEYEVENTF_KEYUP, 0);
}

void PressMouse(BYTE btn) {
    mouse_event(btn, 0, 0, 0, 0);
}

void ReleaseMouse(BYTE btn) {
    mouse_event(btn << 1, 0, 0, 0, 0);
}

// Button states
bool wasConnected = false;
XINPUT_STATE lastState = {};

// PS2 Button Mapping
// On Foot: Left Stick=WASD, Right Stick=Mouse, X=E, Circle=Space, Triangle=T, Square=F
// L1=G, L2=Shift, R1=Fire, R2=R, Dpad=1-4, Select=Tab, Start=Enter

void HandleController(DWORD result, XINPUT_STATE* state) {
    if (result != ERROR_SUCCESS) {
        if (wasConnected) {
            // Controller disconnected - release all keys
            ReleaseKey('W'); ReleaseKey('S'); ReleaseKey('A'); ReleaseKey('D');
            ReleaseKey('E'); ReleaseKey(VK_SPACE); ReleaseKey('T'); ReleaseKey('F');
            ReleaseKey('G'); ReleaseKey('R'); ReleaseKey(VK_SHIFT);
            ReleaseKey('1'); ReleaseKey('2'); ReleaseKey('3'); ReleaseKey('4');
            ReleaseKey(VK_TAB); ReleaseKey(VK_RETURN);
            ReleaseMouse(MOUSEEVENTF_LEFTUP);
            wasConnected = false;
        }
        return;
    }
    
    wasConnected = true;
    XINPUT_GAMEPAD* pad = &state->Gamepad;
    
    // Left Stick - Movement (WASD)
    short lx = pad->sThumbLX;
    short ly = pad->sThumbLY;
    
    if (ly > 5000) PressKey('W'); else if (ly < -5000) PressKey('S'); else { ReleaseKey('W'); ReleaseKey('S'); }
    if (lx > 5000) PressKey('D'); else if (lx < -5000) PressKey('A'); else { ReleaseKey('D'); ReleaseKey('A'); }
    
    // Right Stick - Mouse Aim
    static int accumX = 0, accumY = 0;
    accumX += pad->sThumbRX / 128;
    accumY += pad->sThumbRY / 128;
    if (accumX != 0 || accumY != 0) {
        mouse_event(MOUSEEVENTF_MOVE, accumX, accumY, 0, 0);
        accumX = 0; accumY = 0;
    }
    
    // X button (Cross) - E (Use/Enter)
    if (pad->wButtons & XINPUT_GAMEPAD_A) PressKey('E'); else ReleaseKey('E');
    
    // Circle - Space (Jump)
    if (pad->wButtons & XINPUT_GAMEPAD_B) PressKey(VK_SPACE); else ReleaseKey(VK_SPACE);
    
    // Triangle - T (Turret)
    if (pad->wButtons & XINPUT_GAMEPAD_Y) PressKey('T'); else ReleaseKey('T');
    
    // Square - F (Grapple)
    if (pad->wButtons & XINPUT_GAMEPAD_X) PressKey('F'); else ReleaseKey('F');
    
    // L1 - G (Grenade)
    if (pad->wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER) PressKey('G'); else ReleaseKey('G');
    
    // R1 - Fire (Left Click)
    if (pad->wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) PressMouse(MOUSEEVENTF_LEFTDOWN); else ReleaseMouse(MOUSEEVENTF_LEFTUP);
    
    // L2 - Shift (Target switch)
    if (pad->bLeftTrigger > 50) PressKey(VK_SHIFT); else ReleaseKey(VK_SHIFT);
    
    // R2 - R (Reload)
    if (pad->bRightTrigger > 50) PressKey('R'); else ReleaseKey('R');
    
    // D-Pad - Weapons 1-4
    if (pad->wButtons & XINPUT_GAMEPAD_DPAD_UP) PressKey('1'); else ReleaseKey('1');
    if (pad->wButtons & XINPUT_GAMEPAD_DPAD_DOWN) PressKey('2'); else ReleaseKey('2');
    if (pad->wButtons & XINPUT_GAMEPAD_DPAD_LEFT) PressKey('3'); else ReleaseKey('3');
    if (pad->wButtons & XINPUT_GAMEPAD_DPAD_RIGHT) PressKey('4'); else ReleaseKey('4');
    
    // Select - Tab (PDA)
    if (pad->wButtons & XINPUT_GAMEPAD_BACK) PressKey(VK_TAB); else ReleaseKey(VK_TAB);
    
    // Start - Enter (Pause)
    if (pad->wButtons & XINPUT_GAMEPAD_START) PressKey(VK_RETURN); else ReleaseKey(VK_RETURN);
}

// Hooked XInput GetState
DWORD WINAPI HookGetState(DWORD dwUserIndex, XINPUT_STATE* pState) {
    if (dwUserIndex == 0 && pState) {
        DWORD result = origGetState(dwUserIndex, pState);
        HandleController(result, pState);
        return result;
    }
    return origGetState(dwUserIndex, pState);
}

// Hooked XInput SetState
DWORD WINAPI HookSetState(DWORD dwUserIndex, XINPUT_GAMEPAD* pState) {
    return origSetState(dwUserIndex, pState);
}

// Install hooks
void InstallHooks() {
    // Load original XInput
    HMODULE xinput = LoadLibraryA("xinput1_4.dll");
    if (!xinput) xinput = LoadLibraryA("xinput1_3.dll");
    if (!xinput) xinput = LoadLibraryA("xinput9_1_0.dll");
    
    if (xinput) {
        origGetState = (XInputGetState_t)GetProcAddress(xinput, (LPCSTR)100);
        origSetState = (XInputSetState_t)GetProcAddress(xinput, (LPCSTR)101);
        
        if (origGetState && origSetState) {
            // Hook XInput by modifying IAT (simplified - needs more code for real hook)
            // For now, we'll use a polling method in a separate thread
        }
    }
}

// Polling thread for controller input
DWORD WINAPI PollThread(LPVOID) {
    while (true) {
        XINPUT_STATE state;
        DWORD result = XInputGetState(0, &state);
        HandleController(result, &state);
        Sleep(16); // ~60fps polling
    }
    return 0;
}

// DLL Main
BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    if (fdwReason == DLL_PROCESS_ATTACH) {
        // Create log
        fopen_s(&logFile, "JC1Controller.log", "w");
        if (logFile) {
            fprintf(logFile, "Just Cause 1 Controller Mod Loaded\n");
            fclose(logFile);
        }
        
        // Start polling thread
        CreateThread(NULL, 0, PollThread, NULL, 0, NULL);
    }
    return TRUE;
}
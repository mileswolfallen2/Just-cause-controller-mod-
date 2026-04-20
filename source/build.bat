@echo off
REM Build Just Cause Controller Mod

echo Building Just Cause 1 Controller Mod...
echo.

REM Find cl.exe - search common VS install locations
set "VS_PATH="
for /d %%d in ("C:\Program Files\Microsoft Visual Studio\2022\*") do (
    for /f %%p in ('dir /b "%%d\VC\Tools\MSVC" 2^>nul') do (
        if exist "%%d\VC\Tools\MSVC\%%p\bin\Hostx64\x64\cl.exe" set "VS_PATH=%%d\VC\Tools\MSVC\%%p\bin\Hostx64\x64"
        if exist "%%d\VC\Tools\MSVC\%%p\bin\Hostx86\x86\cl.exe" set "VS_PATH=%%d\VC\Tools\MSVC\%%p\bin\Hostx86\x86"
    )
)

REM If not found, try VS 2019
if not defined VS_PATH for /d %%d in ("C:\Program Files\Microsoft Visual Studio\2019\*") do (
    for /f %%p in ('dir /b "%%d\VC\Tools\MSVC" 2^>nul') do (
        if exist "%%d\VC\Tools\MSVC\%%p\bin\Hostx64\x64\cl.exe" set "VS_PATH=%%d\VC\Tools\MSVC\%%p\bin\Hostx64\x64"
        if exist "%%d\VC\Tools\MSVC\%%p\bin\Hostx86\x86\cl.exe" set "VS_PATH=%%d\VC\Tools\MSVC\%%p\bin\Hostx86\x86"
    )
)

REM If not found, try older location
if not defined VS_PATH if exist "C:\Program Files (x86)\Microsoft Visual Studio\2022\*" (
    for /d %%d in ("C:\Program Files (x86)\Microsoft Visual Studio\2022\*") do (
        for /f %%p in ('dir /b "%%d\VC\Tools\MSVC" 2^>nul') do (
if exist "%%d\VC\Tools\MSVC\%%p\bin\Hostx64\x64\cl.exe" set "VS_PATH=%%d\VC\Tools\MSVC\%%p\bin\Hostx64\x64"
        if exist "%%d\VC\Tools\MSVC\%%p\bin\Hostx86\x86\cl.exe" set "VS_PATH=%%d\VC\Tools\MSVC\%%p\bin\Hostx86\x86"
        if exist "%%d\VC\Tools\MSVC\%%p\bin\HostARM64\ARM64\cl.exe" set "VS_PATH=%%d\VC\Tools\MSVC\%%p\bin\HostARM64\ARM64"
        if exist "%%d\VC\Tools\MSVC\%%p\bin\HostARM64\x64\cl.exe" set "VS_PATH=%%d\VC\Tools\MSVC\%%p\bin\HostARM64\x64"
        )
    )
)

if defined VS_PATH (
    echo Found compiler at: !VS_PATH!
    set "PATH=!VS_PATH;!PATH!"
) else (
    echo ERROR: Visual Studio compiler not found
    echo Please ensure Visual Studio is installed with "Desktop development with C++" workload
    pause
    exit /b 1
)

REM Build the DLL
cl.exe /O2 /MD /W3 /LD /D_CRT_SECURE_NO_WARNINGS JustCauseController.cpp /link winmm.lib /out:JustCauseController.dll /dll

if %errorlevel% neq 0 (
    echo Build FAILED
    pause
    exit /b 1
)

echo.
echo Build succeeded!
echo.
echo Next steps:
echo 1. Rename JustCauseController.dll to JustCauseController.asi
echo 2. Copy to your Just Cause game folder (or scripts/ subfolder)
echo 3. Make sure you have dinput8.dll (ASI Loader) in game folder
echo.

pause
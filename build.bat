@echo off
REM Builds dungeon.exe with the Microsoft C++ compiler (MSVC).
REM Finds Visual Studio automatically and sets up the compiler environment.

setlocal
cd /d "%~dp0"
for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -property installationPath`) do set VSDIR=%%i
if not defined VSDIR (
    echo Visual Studio with C++ tools was not found.
    exit /b 1
)
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

if not exist build mkdir build
cl /nologo /EHsc /std:c++17 /W4 src\*.cpp /Fo:build\ /Fe:build\dungeon.exe
if errorlevel 1 exit /b 1
echo.
echo Build succeeded: build\dungeon.exe

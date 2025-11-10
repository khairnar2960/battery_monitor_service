@echo off
REM Batch file to compile Battery Monitor Service
REM Requires MinGW-w64 or GCC to be installed and in PATH

echo ========================================
echo Battery Monitor Service - Compilation
echo ========================================
echo.

REM Check if source file exists
if not exist battery_monitor_service.c (
    echo ERROR: battery_monitor_service.c not found!
    echo Please ensure the source file is in the current directory.
    pause
    exit /b 1
)

echo Compiling battery_monitor_service.c...
echo.

REM Compile using GCC
gcc -o BatteryMonitorService.exe battery_monitor_service.c -luser32 -ladvapi32 -lpowrprof

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo ERROR: Compilation failed!
    echo.
    echo Make sure you have MinGW-w64 or GCC installed.
    echo Download from: https://www.mingw-w64.org/
    echo.
    pause
    exit /b 1
)

echo.
echo ========================================
echo Compilation successful!
echo ========================================
echo Output: BatteryMonitorService.exe
echo.
echo Next steps:
echo 1. Run install_service.bat as Administrator to install the service
echo 2. Or manually copy BatteryMonitorService.exe to your desired location
echo.
pause

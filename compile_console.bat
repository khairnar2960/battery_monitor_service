@echo off
REM Batch file to compile Battery Monitor Console Test Version

echo ========================================
echo Battery Monitor - Console Test Compilation
echo ========================================
echo.

if not exist battery_monitor_console.c (
    echo ERROR: battery_monitor_console.c not found!
    pause
    exit /b 1
)

echo Compiling battery_monitor_console.c...
echo.

gcc -o BatteryMonitorConsole.exe battery_monitor_console.c -luser32 -ladvapi32 -lpowrprof

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo ERROR: Compilation failed!
    echo Make sure you have MinGW-w64 or GCC installed.
    pause
    exit /b 1
)

echo.
echo ========================================
echo Compilation successful!
echo ========================================
echo Output: BatteryMonitorConsole.exe
echo.
echo You can now run BatteryMonitorConsole.exe to test battery monitoring.
echo This is a console application that does NOT run as a service.
echo.
pause

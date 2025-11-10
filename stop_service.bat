@echo off
REM Batch file to stop Battery Monitor Service
REM MUST BE RUN AS ADMINISTRATOR

echo Stopping Battery Monitor Service...
sc.exe stop BatteryMonitorService

if %ERRORLEVEL% EQU 0 (
    echo Service stopped successfully!
) else (
    echo Failed to stop service!
    echo Make sure the service is running and you have administrator privileges.
)

echo.
pause

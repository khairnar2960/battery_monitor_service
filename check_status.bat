@echo off
REM Batch file to check Battery Monitor Service status

echo ========================================
echo Battery Monitor Service - Status
echo ========================================
echo.

sc.exe query BatteryMonitorService

echo.
echo ========================================
echo Log File Contents (Last 20 lines)
echo ========================================
echo.

if exist "C:\BatteryMonitor\battery_log.txt" (
    powershell -Command "Get-Content 'C:\BatteryMonitor\battery_log.txt' -Tail 20"
) else (
    echo Log file not found: C:\BatteryMonitor\battery_log.txt
)

echo.
pause

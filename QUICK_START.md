# Quick Start Guide - Battery Monitor Service

## Testing First (Recommended)

Before installing as a service, test the battery monitoring functionality:

### 1. Test with Console Version

```bash
# Compile the console test version
compile_console.bat

# Run the test
BatteryMonitorConsole.exe
```

This will show you real-time battery monitoring in a console window.
You can test by:
- Plugging/unplugging your charger
- Letting battery drain to see low battery alerts
- Charging to 100% to see full battery alerts

Press Ctrl+C to exit when done testing.

### 2. Install as Windows Service

Once you've verified the monitoring works correctly:

```bash
# Step 1: Compile the service version
compile.bat

# Step 2: Install as Windows service (Run as Administrator!)
install_service.bat
```

The service will:
- Start automatically
- Run in the background
- Show notifications for battery events
- Log all events to: C:\BatteryMonitor\battery_log.txt

## Common Commands

### Check Service Status
```bash
check_status.bat
```

### Start/Stop Service
```bash
start_service.bat
stop_service.bat
```

### View Logs
```bash
notepad C:\BatteryMonitor\battery_log.txt
```

### Uninstall Service
```bash
uninstall_service.bat
```

## Troubleshooting

**Problem:** Compilation fails
- **Solution:** Install MinGW-w64 from https://www.mingw-w64.org/
- Make sure `gcc` is in your PATH

**Problem:** Service won't start
- **Solution:** Check log file: `C:\BatteryMonitor\battery_log.txt`
- Run installation as Administrator

**Problem:** No notifications appearing
- **Solution:** Check Windows notification settings
- Ensure MessageBox is not blocked by system policies

## Files Created

After installation, you'll have:
```
C:\BatteryMonitor\
├── BatteryMonitorService.exe   (Service executable)
└── battery_log.txt              (Log file)
```

## Next Steps

1. Test with console version first
2. Install as service if satisfied
3. Check logs regularly
4. Customize thresholds if needed (modify source and recompile)

## Need Help?

Check the full README.md for detailed documentation.

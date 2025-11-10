/*
 * Battery Monitor - Console Test Version (FIXED)
 * 
 * This is a simplified console application version for testing
 * battery monitoring functionality before deploying as a service.
 * 
 * Author: Battery Monitor
 * Date: November 2025
 * Platform: Windows 11/10
 */

#define INITGUID  // Must be defined BEFORE including guiddef.h
#include <windows.h>
#include <guiddef.h>
#include <stdio.h>
#include <stdbool.h>

// Battery thresholds
#define LOW_BATTERY_THRESHOLD 20
#define CRITICAL_BATTERY_THRESHOLD 5
#define FULL_BATTERY_THRESHOLD 100

// GUIDs for power notifications - these are now properly initialized
// DEFINE_GUID(GUID_ACDC_POWER_SOURCE, 0x5D3E9A59, 0xE9D5, 0x4B00, 0xA6, 0xBD, 0xFF, 0x34, 0xFF, 0x51, 0x65, 0x48);
// DEFINE_GUID(GUID_BATTERY_PERCENTAGE_REMAINING, 0xA7AD8041, 0xB45A, 0x4CAE, 0x87, 0xA3, 0xEE, 0xCB, 0xB4, 0x68, 0xA9, 0xE1);

// Global variables
HWND g_hWnd = NULL;
HPOWERNOTIFY g_hPowerNotify1 = NULL;
HPOWERNOTIFY g_hPowerNotify2 = NULL;
int g_PreviousBatteryPercent = -1;
bool g_PreviousACLineStatus = false;
bool g_LowBatteryAlerted = false;
bool g_FullBatteryAlerted = false;
bool g_Running = true;

// Function prototypes
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void CheckBatteryStatus();
void PrintBatteryInfo(SYSTEM_POWER_STATUS* sps);

/*
 * Window procedure for receiving power notifications
 */
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
        case WM_POWERBROADCAST:
            if (wParam == PBT_APMPOWERSTATUSCHANGE || wParam == PBT_POWERSETTINGCHANGE)
            {
                printf("\n[Power Event Received]\n");
                CheckBatteryStatus();
            }
            return TRUE;

        case WM_DESTROY:
            g_Running = false;
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
}

/*
 * Print detailed battery information
 */
void PrintBatteryInfo(SYSTEM_POWER_STATUS* sps)
{
    printf("\n========================================\n");
    printf("Battery Status Information\n");
    printf("========================================\n");

    // AC Line Status
    printf("Power Source: ");
    if (sps->ACLineStatus == 0)
        printf("Battery\n");
    else if (sps->ACLineStatus == 1)
        printf("AC Power\n");
    else
        printf("Unknown\n");

    // Battery Flag
    printf("Battery State: ");
    if (sps->BatteryFlag & 128)
        printf("No Battery\n");
    else if (sps->BatteryFlag & 8)
        printf("Charging\n");
    else if (sps->BatteryFlag & 4)
        printf("Critical (< 5%%)\n");
    else if (sps->BatteryFlag & 2)
        printf("Low (< 33%%)\n");
    else if (sps->BatteryFlag & 1)
        printf("High (> 66%%)\n");
    else
        printf("Normal\n");

    // Battery Percentage
    if (sps->BatteryLifePercent == 255)
        printf("Battery Percentage: Unknown\n");
    else
        printf("Battery Percentage: %d%%\n", sps->BatteryLifePercent);

    // Battery Saver Mode
    printf("Battery Saver: %s\n", sps->SystemStatusFlag ? "On" : "Off");

    // Battery Life Time
    if (sps->BatteryLifeTime == (DWORD)-1)
        printf("Time Remaining: Unknown or Charging\n");
    else
    {
        int hours = sps->BatteryLifeTime / 3600;
        int minutes = (sps->BatteryLifeTime % 3600) / 60;
        printf("Time Remaining: %d hours %d minutes\n", hours, minutes);
    }

    printf("========================================\n\n");
}

/*
 * Check battery status and alert if necessary
 */
void CheckBatteryStatus()
{
    SYSTEM_POWER_STATUS sps;

    if (!GetSystemPowerStatus(&sps))
    {
        printf("ERROR: GetSystemPowerStatus failed!\n");
        return;
    }

    int batteryPercent = sps.BatteryLifePercent;
    bool isCharging = (sps.ACLineStatus == 1);
    bool isBatteryPower = (sps.ACLineStatus == 0);

    // Print detailed info
    PrintBatteryInfo(&sps);

    // Check for unknown status
    if (batteryPercent == 255 || sps.ACLineStatus == 255)
    {
        printf("WARNING: Battery status unknown\n");
        return;
    }

    // Check for state changes
    bool percentChanged = (batteryPercent != g_PreviousBatteryPercent);
    bool powerSourceChanged = (isCharging != g_PreviousACLineStatus);

    // Alert on full battery
    if (isCharging && batteryPercent >= FULL_BATTERY_THRESHOLD && !g_FullBatteryAlerted)
    {
        printf("\n🔋 ALERT: Battery fully charged at %d%%!\n", batteryPercent);
        printf("You can unplug the charger.\n\n");
        g_FullBatteryAlerted = true;
        g_LowBatteryAlerted = false;
    }

    // Reset full battery alert when unplugged
    if (!isCharging && g_FullBatteryAlerted)
    {
        g_FullBatteryAlerted = false;
    }

    // Alert on low battery
    if (isBatteryPower && batteryPercent <= LOW_BATTERY_THRESHOLD && !g_LowBatteryAlerted)
    {
        if (batteryPercent <= CRITICAL_BATTERY_THRESHOLD)
        {
            printf("\n⚠️  CRITICAL: Battery is critically low at %d%%!\n", batteryPercent);
            printf("Please plug in charger immediately!\n\n");
        }
        else
        {
            printf("\n⚡ ALERT: Low battery at %d%%\n", batteryPercent);
            printf("Please plug in charger soon.\n\n");
        }
        g_LowBatteryAlerted = true;
        g_FullBatteryAlerted = false;
    }

    // Reset low battery alert when charging
    if (isCharging && g_LowBatteryAlerted)
    {
        g_LowBatteryAlerted = false;
    }

    // Alert on power source change
    if (powerSourceChanged)
    {
        if (isCharging)
        {
            printf("\n🔌 Charger Connected: AC power connected, battery is charging.\n\n");
        }
        else
        {
            printf("\n🔋 Charger Disconnected: Running on battery power.\n\n");
        }
    }

    // Update previous state
    g_PreviousBatteryPercent = batteryPercent;
    g_PreviousACLineStatus = isCharging;
}

/*
 * Main function
 */
int main()
{
    printf("========================================\n");
    printf("Battery Monitor - Console Test Version\n");
    printf("========================================\n");
    printf("Press Ctrl+C to exit\n\n");

    // Create a hidden window for receiving power notifications
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = "BatteryMonitorTestClass";

    if (!RegisterClassEx(&wc))
    {
        printf("ERROR: RegisterClassEx failed!\n");
        return 1;
    }

    g_hWnd = CreateWindowEx(
        0,
        "BatteryMonitorTestClass",
        "Battery Monitor Test",
        0,
        0, 0, 0, 0,
        HWND_MESSAGE,
        NULL,
        GetModuleHandle(NULL),
        NULL
    );

    if (g_hWnd == NULL)
    {
        printf("ERROR: CreateWindowEx failed!\n");
        return 1;
    }

    // Register for power notifications
    g_hPowerNotify1 = RegisterPowerSettingNotification(
        g_hWnd,
        &GUID_ACDC_POWER_SOURCE,
        DEVICE_NOTIFY_WINDOW_HANDLE
    );

    g_hPowerNotify2 = RegisterPowerSettingNotification(
        g_hWnd,
        &GUID_BATTERY_PERCENTAGE_REMAINING,
        DEVICE_NOTIFY_WINDOW_HANDLE
    );

    if (g_hPowerNotify1 == NULL || g_hPowerNotify2 == NULL)
    {
        printf("WARNING: RegisterPowerSettingNotification failed!\n");
        printf("Will use polling mode only.\n\n");
    }
    else
    {
        printf("✅ Power notifications registered successfully!\n");
        printf("Monitoring battery events...\n\n");
    }

    // Initial battery check
    printf("Initial battery status:\n");
    CheckBatteryStatus();

    // Message loop with periodic checks
    MSG msg;
    DWORD lastCheck = GetTickCount();
    const DWORD CHECK_INTERVAL = 30000; // 30 seconds

    while (g_Running)
    {
        // Check for messages (non-blocking)
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                g_Running = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        // Periodic battery check
        DWORD currentTime = GetTickCount();
        if (currentTime - lastCheck >= CHECK_INTERVAL)
        {
            printf("\n[Periodic Check - %d seconds elapsed]\n", CHECK_INTERVAL / 1000);
            CheckBatteryStatus();
            lastCheck = currentTime;
        }

        // Sleep to avoid busy waiting
        Sleep(100);
    }

    // Cleanup
    if (g_hPowerNotify1) UnregisterPowerSettingNotification(g_hPowerNotify1);
    if (g_hPowerNotify2) UnregisterPowerSettingNotification(g_hPowerNotify2);
    if (g_hWnd) DestroyWindow(g_hWnd);

    printf("\nBattery Monitor stopped.\n");
    return 0;
}

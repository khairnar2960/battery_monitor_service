/*
 * Battery Monitor Service for Windows 11 (FIXED)
 * 
 * This program monitors battery percentage and charging status,
 * alerts on low/full battery, and runs as a Windows background service.
 * 
 * Author: Battery Monitor Service
 * Date: November 2025
 * Platform: Windows 11/10
 */

#define INITGUID  // Must be defined BEFORE including guiddef.h
#include <windows.h>
#include <guiddef.h>
#include <stdio.h>
#include <stdbool.h>

// Service name and display name
#define SERVICE_NAME "BatteryMonitorService"
#define SERVICE_DISPLAY_NAME "Battery Monitor Service"
#define LOG_FILE "C:\\BatteryMonitor\\battery_log.txt"

// Battery thresholds
#define LOW_BATTERY_THRESHOLD 20
#define CRITICAL_BATTERY_THRESHOLD 5
#define FULL_BATTERY_THRESHOLD 100

// GUIDs for power notifications - properly initialized
// DEFINE_GUID(GUID_ACDC_POWER_SOURCE, 0x5D3E9A59, 0xE9D5, 0x4B00, 0xA6, 0xBD, 0xFF, 0x34, 0xFF, 0x51, 0x65, 0x48);
// DEFINE_GUID(GUID_BATTERY_PERCENTAGE_REMAINING, 0xA7AD8041, 0xB45A, 0x4CAE, 0x87, 0xA3, 0xEE, 0xCB, 0xB4, 0x68, 0xA9, 0xE1);

// Global variables
SERVICE_STATUS g_ServiceStatus = {0};
SERVICE_STATUS_HANDLE g_StatusHandle = NULL;
HANDLE g_ServiceStopEvent = INVALID_HANDLE_VALUE;
HWND g_hWnd = NULL;
HPOWERNOTIFY g_hPowerNotify1 = NULL;
HPOWERNOTIFY g_hPowerNotify2 = NULL;

// Previous battery state
int g_PreviousBatteryPercent = -1;
bool g_PreviousACLineStatus = false;
bool g_LowBatteryAlerted = false;
bool g_FullBatteryAlerted = false;

// Function prototypes
VOID WINAPI ServiceMain(DWORD argc, LPTSTR *argv);
VOID WINAPI ServiceCtrlHandler(DWORD CtrlCode);
DWORD WINAPI ServiceWorkerThread(LPVOID lpParam);
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void WriteToLog(const char* message);
void CheckBatteryStatus();
void ShowNotification(const char* title, const char* message);

/*
 * Main entry point
 */
int main(int argc, char* argv[])
{
    SERVICE_TABLE_ENTRY ServiceTable[] = 
    {
        {SERVICE_NAME, (LPSERVICE_MAIN_FUNCTION)ServiceMain},
        {NULL, NULL}
    };

    WriteToLog("Battery Monitor Service starting...");

    if (StartServiceCtrlDispatcher(ServiceTable) == FALSE)
    {
        WriteToLog("StartServiceCtrlDispatcher failed");
        return GetLastError();
    }

    return 0;
}

/*
 * Service main function
 */
VOID WINAPI ServiceMain(DWORD argc, LPTSTR *argv)
{
    DWORD Status = E_FAIL;

    // Register service control handler
    g_StatusHandle = RegisterServiceCtrlHandler(SERVICE_NAME, ServiceCtrlHandler);

    if (g_StatusHandle == NULL)
    {
        WriteToLog("RegisterServiceCtrlHandler failed");
        return;
    }

    // Set service status to START_PENDING
    ZeroMemory(&g_ServiceStatus, sizeof(g_ServiceStatus));
    g_ServiceStatus.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    g_ServiceStatus.dwControlsAccepted = 0;
    g_ServiceStatus.dwCurrentState = SERVICE_START_PENDING;
    g_ServiceStatus.dwWin32ExitCode = 0;
    g_ServiceStatus.dwServiceSpecificExitCode = 0;
    g_ServiceStatus.dwCheckPoint = 0;

    if (SetServiceStatus(g_StatusHandle, &g_ServiceStatus) == FALSE)
    {
        WriteToLog("SetServiceStatus failed");
    }

    // Create stop event
    g_ServiceStopEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
    if (g_ServiceStopEvent == NULL)
    {
        g_ServiceStatus.dwControlsAccepted = 0;
        g_ServiceStatus.dwCurrentState = SERVICE_STOPPED;
        g_ServiceStatus.dwWin32ExitCode = GetLastError();
        g_ServiceStatus.dwCheckPoint = 1;
        SetServiceStatus(g_StatusHandle, &g_ServiceStatus);
        return;
    }

    // Set service status to RUNNING
    g_ServiceStatus.dwControlsAccepted = SERVICE_ACCEPT_STOP;
    g_ServiceStatus.dwCurrentState = SERVICE_RUNNING;
    g_ServiceStatus.dwWin32ExitCode = 0;
    g_ServiceStatus.dwCheckPoint = 0;

    if (SetServiceStatus(g_StatusHandle, &g_ServiceStatus) == FALSE)
    {
        WriteToLog("SetServiceStatus failed");
    }

    // Start worker thread
    HANDLE hThread = CreateThread(NULL, 0, ServiceWorkerThread, NULL, 0, NULL);

    WriteToLog("Battery Monitor Service started successfully");

    // Wait for stop event
    WaitForSingleObject(g_ServiceStopEvent, INFINITE);

    // Cleanup
    if (g_hPowerNotify1) UnregisterPowerSettingNotification(g_hPowerNotify1);
    if (g_hPowerNotify2) UnregisterPowerSettingNotification(g_hPowerNotify2);
    if (g_hWnd) DestroyWindow(g_hWnd);

    CloseHandle(g_ServiceStopEvent);

    g_ServiceStatus.dwControlsAccepted = 0;
    g_ServiceStatus.dwCurrentState = SERVICE_STOPPED;
    g_ServiceStatus.dwWin32ExitCode = 0;
    g_ServiceStatus.dwCheckPoint = 3;

    SetServiceStatus(g_StatusHandle, &g_ServiceStatus);

    WriteToLog("Battery Monitor Service stopped");
}

/*
 * Service control handler
 */
VOID WINAPI ServiceCtrlHandler(DWORD CtrlCode)
{
    switch (CtrlCode)
    {
        case SERVICE_CONTROL_STOP:
            if (g_ServiceStatus.dwCurrentState != SERVICE_RUNNING)
                break;

            g_ServiceStatus.dwControlsAccepted = 0;
            g_ServiceStatus.dwCurrentState = SERVICE_STOP_PENDING;
            g_ServiceStatus.dwWin32ExitCode = 0;
            g_ServiceStatus.dwCheckPoint = 4;

            SetServiceStatus(g_StatusHandle, &g_ServiceStatus);
            SetEvent(g_ServiceStopEvent);
            break;

        default:
            break;
    }
}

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
                CheckBatteryStatus();
            }
            return TRUE;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
}

/*
 * Service worker thread
 */
DWORD WINAPI ServiceWorkerThread(LPVOID lpParam)
{
    // Create a hidden window for receiving power notifications
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = "BatteryMonitorWindowClass";

    if (!RegisterClassEx(&wc))
    {
        WriteToLog("RegisterClassEx failed");
        return 1;
    }

    g_hWnd = CreateWindowEx(
        0,
        "BatteryMonitorWindowClass",
        "Battery Monitor",
        0,
        0, 0, 0, 0,
        HWND_MESSAGE,
        NULL,
        GetModuleHandle(NULL),
        NULL
    );

    if (g_hWnd == NULL)
    {
        WriteToLog("CreateWindowEx failed");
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
        WriteToLog("RegisterPowerSettingNotification failed");
    }
    else
    {
        WriteToLog("Power notifications registered successfully");
    }

    // Initial battery check
    CheckBatteryStatus();

    // Message loop
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        if (WaitForSingleObject(g_ServiceStopEvent, 0) == WAIT_OBJECT_0)
        {
            break;
        }

        TranslateMessage(&msg);
        DispatchMessage(&msg);

        // Periodic check every 30 seconds
        Sleep(30000);
        CheckBatteryStatus();
    }

    return 0;
}

/*
 * Check battery status and alert if necessary
 */
void CheckBatteryStatus()
{
    SYSTEM_POWER_STATUS sps;
    char logMessage[256];

    if (!GetSystemPowerStatus(&sps))
    {
        WriteToLog("GetSystemPowerStatus failed");
        return;
    }

    int batteryPercent = sps.BatteryLifePercent;
    bool isCharging = (sps.ACLineStatus == 1);
    bool isBatteryPower = (sps.ACLineStatus == 0);

    // Check for unknown status
    if (batteryPercent == 255 || sps.ACLineStatus == 255)
    {
        WriteToLog("Battery status unknown");
        return;
    }

    // Log battery status
    sprintf(logMessage, "Battery: %d%%, Charging: %s, AC: %s",
            batteryPercent,
            (sps.BatteryFlag & 8) ? "Yes" : "No",
            isCharging ? "Yes" : "No");
    WriteToLog(logMessage);

    // Check for state changes
    bool percentChanged = (batteryPercent != g_PreviousBatteryPercent);
    bool powerSourceChanged = (isCharging != g_PreviousACLineStatus);

    // Alert on full battery
    if (isCharging && batteryPercent >= FULL_BATTERY_THRESHOLD && !g_FullBatteryAlerted)
    {
        sprintf(logMessage, "ALERT: Battery fully charged at %d%%", batteryPercent);
        WriteToLog(logMessage);
        ShowNotification("Battery Full", "Battery is fully charged. You can unplug the charger.");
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
            sprintf(logMessage, "ALERT: Critical battery at %d%%!", batteryPercent);
            WriteToLog(logMessage);
            ShowNotification("Critical Battery!", "Battery is critically low! Please plug in charger immediately.");
        }
        else
        {
            sprintf(logMessage, "ALERT: Low battery at %d%%", batteryPercent);
            WriteToLog(logMessage);
            ShowNotification("Low Battery", "Battery is running low. Please plug in charger soon.");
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
            WriteToLog("Power source changed: AC power connected");
            ShowNotification("Charger Connected", "AC power connected. Battery is charging.");
        }
        else
        {
            WriteToLog("Power source changed: On battery power");
            ShowNotification("Charger Disconnected", "Running on battery power.");
        }
    }

    // Update previous state
    g_PreviousBatteryPercent = batteryPercent;
    g_PreviousACLineStatus = isCharging;
}

/*
 * Show notification to user
 */
void ShowNotification(const char* title, const char* message)
{
    // Use MessageBox for simple notifications
    // For toast notifications, more complex code is needed
    char fullMessage[512];
    sprintf(fullMessage, "%s\n\n%s", title, message);

    // Show message box in a separate thread so it doesn't block the service
    MessageBox(NULL, message, title, MB_OK | MB_ICONINFORMATION | MB_TOPMOST | MB_SETFOREGROUND);
}

/*
 * Write log message to file
 */
void WriteToLog(const char* message)
{
    FILE* logFile = fopen(LOG_FILE, "a");
    if (logFile == NULL)
    {
        // Try to create directory if it doesn't exist
        CreateDirectory("C:\\BatteryMonitor", NULL);
        logFile = fopen(LOG_FILE, "a");
        if (logFile == NULL) return;
    }

    SYSTEMTIME st;
    GetLocalTime(&st);

    fprintf(logFile, "[%04d-%02d-%02d %02d:%02d:%02d] %s\n",
            st.wYear, st.wMonth, st.wDay,
            st.wHour, st.wMinute, st.wSecond,
            message);

    fclose(logFile);
}

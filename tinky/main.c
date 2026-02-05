#include "tinky.h"

const COMMAND commands[4] = { { "install", install_service },
                              { "stop", stop_service },
                              { "start", start_service },
                              { "delete", delete_service } };

SERVICE_STATUS service_status = { 0 };
SERVICE_STATUS_HANDLE service_status_handle = NULL;
HANDLE service_stop_event = INVALID_HANDLE_VALUE;

int
install_service(void)
{
    SC_HANDLE hSCManager;
    SC_HANDLE hService;
    TCHAR szPath[MAX_PATH];

    if (GetModuleFileName(NULL, szPath, MAX_PATH) == 0) {
        printf("GetModuleFileName failed (%lu)\n", GetLastError());
        return 1;
    }

    hSCManager = OpenSCManager(NULL, NULL, SC_MANAGER_CREATE_SERVICE);
    if (hSCManager == NULL) {
        printf("OpenSCManager failed (%lu)\n", GetLastError());
        return 1;
    }

    hService = CreateService(hSCManager,
                             SERVICE_NAME,
                             SERVICE_NAME,
                             SERVICE_ALL_ACCESS,
                             SERVICE_WIN32_OWN_PROCESS,
                             SERVICE_DEMAND_START,
                             SERVICE_ERROR_NORMAL,
                             szPath,
                             NULL,
                             NULL,
                             NULL,
                             NULL,
                             NULL);
    if (hService == NULL) {
        printf("CreateService failed (%lu)\n", GetLastError());
        CloseServiceHandle(hSCManager);
        return 1;
    } else {
        printf("Service installed successfully\n");
    }

    CloseServiceHandle(hService);
    CloseServiceHandle(hSCManager);
    return 0;
}

int
start_service(void)
{
    SERVICE_STATUS_PROCESS ssStatus;
    DWORD dwOldCheckPoint;
    DWORD dwStartTickCount;
    DWORD dwWaitTime;
    DWORD dwBytesNeeded;

    SC_HANDLE hSCManager;
    SC_HANDLE hService;

    hSCManager = OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (hSCManager == NULL) {
        printf("OpenSCManager failed (%lu)\n", GetLastError());
        return 1;
    }

    hService = OpenService(hSCManager, SERVICE_NAME, SERVICE_ALL_ACCESS);
    if (hService == NULL) {
        printf("OpenService failed (%lu)\n", GetLastError());
        CloseServiceHandle(hSCManager);
        return 1;
    }

    if (!QueryServiceStatusEx(hService,
                              SC_STATUS_PROCESS_INFO,
                              (LPBYTE)&ssStatus,
                              sizeof(SERVICE_STATUS_PROCESS),
                              &dwBytesNeeded)) {
        printf("QueryServiceStatusEx failed (%lu)\n", GetLastError());
        goto EXIT_ERROR;
    }

    if (ssStatus.dwCurrentState != SERVICE_STOPPED &&
        ssStatus.dwCurrentState != SERVICE_STOP_PENDING) {
        printf("Cannot start the service because it is already running\n");
        goto EXIT_ERROR;
    }

    dwStartTickCount = GetTickCount();
    dwOldCheckPoint = ssStatus.dwCheckPoint;

    while (ssStatus.dwCurrentState == SERVICE_STOP_PENDING) {
        dwWaitTime = ssStatus.dwWaitHint / 10;
        if (dwWaitTime < 1000)
            dwWaitTime = 1000;
        else if (dwWaitTime > 10000)
            dwWaitTime = 10000;

        Sleep(dwWaitTime);

        if (!QueryServiceStatusEx(hService,
                                  SC_STATUS_PROCESS_INFO,
                                  (LPBYTE)&ssStatus,
                                  sizeof(SERVICE_STATUS_PROCESS),
                                  &dwBytesNeeded)) {
            printf("QueryServiceStatusEx failed (%lu)\n", GetLastError());
            goto EXIT_ERROR;
        }

        if (ssStatus.dwCheckPoint > dwOldCheckPoint) {
            dwStartTickCount = GetTickCount();
            dwOldCheckPoint = ssStatus.dwCheckPoint;
        } else {
            if (GetTickCount() - dwStartTickCount > ssStatus.dwWaitHint) {
                printf("Timeout waiting for service to stop\n");
                goto EXIT_ERROR;
            }
        }
    }

    if (!StartService(hService, 0, NULL)) {
        printf("StartService failed (%lu)\n", GetLastError());
        goto EXIT_ERROR;
    } else {
        printf("Service start pending...\n");
    }

    if (!QueryServiceStatusEx(hService,
                              SC_STATUS_PROCESS_INFO,
                              (LPBYTE)&ssStatus,
                              sizeof(SERVICE_STATUS_PROCESS),
                              &dwBytesNeeded)) {
        printf("QueryServiceStatusEx failed (%lu)\n", GetLastError());
        goto EXIT_ERROR;
    }

    dwStartTickCount = GetTickCount();
    dwOldCheckPoint = ssStatus.dwCheckPoint;

    while (ssStatus.dwCurrentState == SERVICE_START_PENDING) {
        dwWaitTime = ssStatus.dwWaitHint / 10;
        if (dwWaitTime < 1000)
            dwWaitTime = 1000;
        else if (dwWaitTime > 10000)
            dwWaitTime = 10000;

        Sleep(dwWaitTime);

        if (!QueryServiceStatusEx(hService,
                                  SC_STATUS_PROCESS_INFO,
                                  (LPBYTE)&ssStatus,
                                  sizeof(SERVICE_STATUS_PROCESS),
                                  &dwBytesNeeded)) {
            printf("QueryServiceStatusEx failed (%lu)\n", GetLastError());
            goto EXIT_ERROR;
        }

        if (ssStatus.dwCheckPoint > dwOldCheckPoint) {
            dwStartTickCount = GetTickCount();
            dwOldCheckPoint = ssStatus.dwCheckPoint;
        } else {
            if (GetTickCount() - dwStartTickCount > ssStatus.dwWaitHint) {
                break;
            }
        }
    }

    if (ssStatus.dwCurrentState == SERVICE_RUNNING) {
        printf("Service started successfully\n");
    } else {
        printf("Service not started. \n");
        printf("  Current State: %lu\n", ssStatus.dwCurrentState);
        printf("  Exit Code: %lu\n", ssStatus.dwWin32ExitCode);
        printf("  Check Point: %lu\n", ssStatus.dwCheckPoint);
        printf("  Wait Hint: %lu\n", ssStatus.dwWaitHint);
    }

    CloseServiceHandle(hService);
    CloseServiceHandle(hSCManager);
    return 0;

EXIT_ERROR:
    CloseServiceHandle(hService);
    CloseServiceHandle(hSCManager);
    return 1;
};

int
stop_service(void)
{
    SERVICE_STATUS_PROCESS ssStatus;
    DWORD dwOldCheckPoint;
    DWORD dwStartTickCount;
    DWORD dwWaitTime;
    DWORD dwBytesNeeded;

    SC_HANDLE hSCManager;
    SC_HANDLE hService;

    hSCManager = OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (hSCManager == NULL) {
        printf("OpenSCManager failed (%lu)\n", GetLastError());
        return 1;
    }

    hService = OpenService(hSCManager,
                           SERVICE_NAME,
                           SERVICE_STOP | SERVICE_QUERY_STATUS |
                             SERVICE_ENUMERATE_DEPENDENTS);
    if (hService == NULL) {
        printf("OpenService failed (%lu)\n", GetLastError());
        CloseServiceHandle(hSCManager);
        return 1;
    }

    if (!QueryServiceStatusEx(hService,
                              SC_STATUS_PROCESS_INFO,
                              (LPBYTE)&ssStatus,
                              sizeof(SERVICE_STATUS_PROCESS),
                              &dwBytesNeeded)) {
        printf("QueryServiceStatusEx failed (%lu)\n", GetLastError());
        goto EXIT_ERROR;
    }

    if (ssStatus.dwCurrentState == SERVICE_STOPPED) {
        printf("Service is already stopped\n");
        goto EXIT_ERROR;
    }

    dwStartTickCount = GetTickCount();
    dwOldCheckPoint = ssStatus.dwCheckPoint;

    while (ssStatus.dwCurrentState == SERVICE_STOP_PENDING) {
        printf("Service stop pending...\n");

        dwWaitTime = ssStatus.dwWaitHint / 10;
        if (dwWaitTime < 1000)
            dwWaitTime = 1000;
        else if (dwWaitTime > 10000)
            dwWaitTime = 10000;

        Sleep(dwWaitTime);

        if (!QueryServiceStatusEx(hService,
                                  SC_STATUS_PROCESS_INFO,
                                  (LPBYTE)&ssStatus,
                                  sizeof(SERVICE_STATUS_PROCESS),
                                  &dwBytesNeeded)) {
            printf("QueryServiceStatusEx failed (%lu)\n", GetLastError());
            goto EXIT_ERROR;
        }

        if (ssStatus.dwCheckPoint > dwOldCheckPoint) {
            dwStartTickCount = GetTickCount();
            dwOldCheckPoint = ssStatus.dwCheckPoint;
        } else {
            if (ssStatus.dwCurrentState == SERVICE_STOPPED) {
                printf("Service stopped successfully\n");
                break;
            }

            if (GetTickCount() - dwStartTickCount > ssStatus.dwWaitHint) {
                printf("Timeout waiting for service to stop\n");
                goto EXIT_ERROR;
            }
        }
    }

    if (!ControlService(
          hService, SERVICE_CONTROL_STOP, (LPSERVICE_STATUS)&ssStatus)) {
        printf("ControlService failed (%lu)\n", GetLastError());
        goto EXIT_ERROR;
    } else {
        printf("Service stop pending...\n");
    }

    dwStartTickCount = GetTickCount();
    dwOldCheckPoint = ssStatus.dwCheckPoint;

    while (ssStatus.dwCurrentState != SERVICE_STOPPED) {
        dwWaitTime = ssStatus.dwWaitHint / 10;
        if (dwWaitTime < 1000)
            dwWaitTime = 1000;
        else if (dwWaitTime > 10000)
            dwWaitTime = 10000;

        Sleep(dwWaitTime);

        if (!QueryServiceStatusEx(hService,
                                  SC_STATUS_PROCESS_INFO,
                                  (LPBYTE)&ssStatus,
                                  sizeof(SERVICE_STATUS_PROCESS),
                                  &dwBytesNeeded)) {
            printf("QueryServiceStatusEx failed (%lu)\n", GetLastError());
            goto EXIT_ERROR;
        }

        if (ssStatus.dwCheckPoint > dwOldCheckPoint) {
            dwStartTickCount = GetTickCount();
            dwOldCheckPoint = ssStatus.dwCheckPoint;
        } else {
            if (ssStatus.dwCurrentState == SERVICE_STOPPED) {
                printf("Service stopped successfully\n");
                break;
            }

            if (GetTickCount() - dwStartTickCount > ssStatus.dwWaitHint) {
                printf("Timeout waiting for service to stop\n");
                goto EXIT_ERROR;
            }
        }
    }

    CloseServiceHandle(hService);
    CloseServiceHandle(hSCManager);
    return 0;

EXIT_ERROR:
    CloseServiceHandle(hService);
    CloseServiceHandle(hSCManager);
    return 1;
};

int
delete_service(void)
{
    SC_HANDLE hSCManager;
    SC_HANDLE hService;
    TCHAR szPath[MAX_PATH];

    if (GetModuleFileName(NULL, szPath, MAX_PATH) == 0) {
        printf("GetModuleFileName failed (%lu)\n", GetLastError());
        return 1;
    }

    hSCManager = OpenSCManager(NULL, NULL, SC_MANAGER_CREATE_SERVICE);
    if (hSCManager == NULL) {
        printf("OpenSCManager failed (%lu)\n", GetLastError());
        return 1;
    }

    hService = OpenService(hSCManager, SERVICE_NAME, DELETE);
    if (hService == NULL) {
        printf("OpenService failed (%lu)\n", GetLastError());
        CloseServiceHandle(hSCManager);
        return 1;
    }

    int success = DeleteService(hService);
    if (success == 0) {
        printf("DeleteService failed (%lu)\n", GetLastError());
    } else {
        printf("Service deleted successfully\n");
    }
    CloseServiceHandle(hService);
    CloseServiceHandle(hSCManager);

    return success;
};

int
main(int argc, char* argv[])
{
    SERVICE_TABLE_ENTRY ServiceTable[] = {
        { SERVICE_NAME, (LPSERVICE_MAIN_FUNCTION)ServiceMain }, { NULL, NULL }
    };

    if (argc < 2) {
        if (StartServiceCtrlDispatcher(ServiceTable) == FALSE) {
            DWORD error = GetLastError();
            if (error == ERROR_FAILED_SERVICE_CONTROLLER_CONNECT) {
                fprintf(stderr, "Usage: %s <command>\n", argv[0]);
                fprintf(stderr, "Commands:\n");
                for (int i = 0; i < 4; i++) {
                    fprintf(stderr, "  %s\n", commands[i].name);
                }
                return 1;
            }
            return (int)error;
        }
        return 0;
    }

    for (int i = 0; i < 4; i++) {
        if (strcmp(argv[1], commands[i].name) == 0) {
            return commands[i].handler();
        }
    }

    fprintf(stderr, "Unknown command: %s\n", argv[1]);
    return 1;
}

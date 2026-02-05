#include "tinky.h"

VOID WINAPI
ServiceCtrlHandler(DWORD CtrlCode)
{
    switch (CtrlCode) {
        case SERVICE_CONTROL_STOP:
            if (service_status.dwCurrentState != SERVICE_RUNNING)
                break;

            service_status.dwControlsAccepted = 0;
            service_status.dwCurrentState = SERVICE_STOP_PENDING;
            service_status.dwWin32ExitCode = 0;
            service_status.dwCheckPoint = 4;

            if (SetServiceStatus(service_status_handle, &service_status) ==
                FALSE) {
                OutputDebugString(
                  "Tinky: ServiceCtrlHandler: SetServiceStatus returned error");
            }

            SetEvent(service_stop_event);
            break;

        default:
            break;
    }
}

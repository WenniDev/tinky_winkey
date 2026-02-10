#ifndef TINKY_H
#define TINKY_H

#include <windows.h>

#include <libloaderapi.h>
#include <stdio.h>
#include <winsvc.h>

#define SERVICE_NAME "tinky"
#define LOGGER_NAME "winkey.exe"

int install_service(void);
int start_service(void);
int stop_service(void);
int delete_service(void);

typedef struct _COMMAND {
    const char *name;
    int (*handler)(void);
} COMMAND;

extern const COMMAND commands[4];

extern SERVICE_STATUS service_status;
extern SERVICE_STATUS_HANDLE service_status_handle;
extern HANDLE service_stop_event;

VOID WINAPI ServiceMain(DWORD argc, LPTSTR *argv);
VOID WINAPI ServiceCtrlHandler(DWORD);
DWORD WINAPI ServiceWorkerThread(LPVOID lpParam);

#endif // TINKY_H

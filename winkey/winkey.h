#ifndef KEYBIND_H
#define KEYBIND_H

#include <windows.h>

#define LOG_FILE "C:\\Users\\joach\\keylog.txt"

int create_log_file(void);
void log_file(const char *data);

const char *GetKeyName(DWORD vkCode);

void install_keyboard_hook(void);
void uninstall_keyboard_hook(void);

#endif // KEYBIND_H

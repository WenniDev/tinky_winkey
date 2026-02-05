#ifndef KEYBIND_H
#define KEYBIND_H
#include <windows.h>

const char *GetKeyName(DWORD vkCode);

LRESULT CALLBACK KeyboardLLProc(int nCode, WPARAM wParam, LPARAM lParam);

HHOOK install_key_hook();
void uninstall_key_hook(HHOOK hhkLowLevelKybd);

#endif // KEYBIND_H

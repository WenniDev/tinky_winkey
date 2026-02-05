#include "winkey.h"
#include <stdio.h>

LRESULT CALLBACK
KeyboardLLProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    KBDLLHOOKSTRUCT* p = (KBDLLHOOKSTRUCT*)lParam;

    if (nCode == HC_ACTION) {
        if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
            const char* keyName = GetKeyName(p->vkCode);

            if (keyName != NULL) {
                printf("%s", keyName);
            } else {
                BYTE keyboardState[256];
                WORD asciiValue;
                GetKeyboardState(keyboardState);

                if (ToAscii(
                      p->vkCode, p->scanCode, keyboardState, &asciiValue, 0) ==
                    1) {
                    printf("%c", (char)asciiValue);
                }
            }
            fflush(stdout);
        }
    }

    return CallNextHookEx(NULL, nCode, wParam, lParam);
}

HHOOK
install_key_hook()
{
    return SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardLLProc, 0, 0);
}

void
uninstall_key_hook(HHOOK hhkLowLevelKybd)
{
    UnhookWindowsHookEx(hhkLowLevelKybd);
}

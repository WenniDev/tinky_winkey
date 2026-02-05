#include "winkey.h"

int main(void) {
    HHOOK hhkLowLevelKybd =
        SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardLLProc, 0, 0);

    MSG msg;
    while (!GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    UnhookWindowsHookEx(hhkLowLevelKybd);

    return (0);
}

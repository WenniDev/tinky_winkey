#include "winkey.h"
#include <locale.h>

int main(void) {
    setlocale(LC_ALL, "");
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    install_keyboard_hook();

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    uninstall_keyboard_hook();
    return (0);
}

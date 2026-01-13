#include <Windows.h>
#include "hotkey/HotKeyManager.h"

int WINAPI WinMain(
   _In_ HINSTANCE hInstance,
   _In_opt_ HINSTANCE hPrevInstance,
   _In_ LPSTR lpCmdLine,
	_In_ int nCmdShow
) {
    HotKeyManager hotkey;

    if (!hotkey.registerHotKey(nullptr)) {
        MessageBoxA(
            nullptr,
            "Failed to register hotkey.",
            "Assistant Error",
            MB_OK | MB_ICONERROR
        );
        return -1;
    }

    MSG msg;

    while (GetMessage(&msg, nullptr, 0, 0)) {
        if (msg.message == WM_HOTKEY) {
            MessageBoxA(
                nullptr,
                "Hotkey triggered!",
                "Assistant",
                MB_OK | MB_ICONINFORMATION
            );
        }
    }

    hotkey.unregisterHotKey(nullptr);
    return 0;
}
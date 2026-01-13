#include "HotKeyManager.h"

HotKeyManager::HotKeyManager() {}

HotKeyManager::~HotKeyManager() {}

bool HotKeyManager::registerHotKey(HWND hwnd) {
	return RegisterHotKey(
		hwnd,
		HOTKEY_ID,
		MOD_CONTROL | MOD_ALT,
		'A'//'A'Is a Role initial(Can custom)
	);
}

void HotKeyManager::unregisterHotKey(HWND hwnd) {
	UnregisterHotKey(hwnd, HOTKEY_ID);
}
#pragma once
#include<Windows.h>

class HotKeyManager {
public:
	HotKeyManager();
	~HotKeyManager();

	bool registerHotKey(HWND hwnd);
	void unregisterHotKey(HWND hwnd);

	static constexpr int HOTKEY_ID = 1;
};

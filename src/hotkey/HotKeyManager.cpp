#include "HotKeyManager.h"
#include <Windows.h>

HotKeyManager::HotKeyManager() {
    // 构造函数：当前不需要特殊初始化
}

HotKeyManager::~HotKeyManager() {
    // 析构函数：当前不需要特殊清理
}

/*
registerHotKey
- 作用：为指定窗口注册一个全局热键 (Ctrl + Alt + 'A')。
- 参数：
    - hwnd: 接收 WM_HOTKEY 消息的窗口句柄。调用方应确保该窗口在热键触发时仍然有效。
- 返回：
    - true  -> 注册成功
    - false -> 注册失败（可使用 GetLastError() 获取具体错误码以便诊断）
- 说明：
    - HOTKEY_ID 是用于标识此热键的整型 ID，定义在类中（应当唯一以免冲突）。
    - 虚拟键码这里使用字符常量 'A'，其值为 0x41，对应字母 A；如果需要其他键，可使用 VK_* 常量或相应的虚拟键码。
    - 修饰键使用 MOD_CONTROL | MOD_ALT 表示 Ctrl + Alt。可根据需要添加 MOD_SHIFT、MOD_WIN 等。
*/
bool HotKeyManager::registerHotKey(HWND hwnd) {
    return RegisterHotKey(
        hwnd,                   // 目标窗口句柄：接收 WM_HOTKEY
        HOTKEY_ID,              // 热键 ID：用以在 WM_HOTKEY 消息中识别
        MOD_CONTROL | MOD_ALT,  // 修饰键：Ctrl + Alt
        'A'                     // 虚拟键码：'A' (0x41)。可替换为 VK_* 常量
    ) != 0;
}

/*
unregisterHotKey
- 作用：撤销之前为指定窗口注册的热键。
- 参数：
    - hwnd: 与注册时使用相同的窗口句柄。
- 说明：
    - 调用 UnregisterHotKey 以确保在窗口销毁或不再需要热键时释放系统资源。
    - 即使之前未成功注册，调用 UnregisterHotKey 是安全的；如果未注册则无效果。
*/
void HotKeyManager::unregisterHotKey(HWND hwnd) {
    UnregisterHotKey(hwnd, HOTKEY_ID);
}
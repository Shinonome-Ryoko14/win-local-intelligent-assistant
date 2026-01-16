#pragma once
#include <Windows.h>

/// @brief 管理应用的热键（HotKey）注册与注销。
/// 
/// 该类封装了对 Win32 API `RegisterHotKey` / `UnregisterHotKey` 的调用（在实现文件中）。
/// 调用者应为需要接收热键消息的窗口句柄调用 `registerHotKey`，并在不需要时调用 `unregisterHotKey`。
class HotKeyManager {
public:
	/// @brief 构造函数
	/// 
	/// 初始化 `HotKeyManager` 实例。当前实现无需特殊初始化，但保留构造函数以便将来扩展。
	HotKeyManager();

	/// @brief 析构函数
	///
	/// 在对象销毁时负责清理资源。实现中应确保已注销任何已注册的热键以避免资源泄漏或悬挂的回调。
	~HotKeyManager();

	/// @brief 为指定窗口注册热键
	///
	/// @param hwnd 接收热键消息的窗口句柄（HWND）。该窗口将在收到热键时收到 `WM_HOTKEY` 消息。
	/// @return 如果注册成功返回 `true`，否则返回 `false`（例如热键已被系统或其他应用占用）。
	///
	/// 注意：实际注册通过 Win32 API 完成（见实现文件）。在失败时可以通过 `GetLastError()` 获取详细错误码。
	bool registerHotKey(HWND hwnd);

	/// @brief 取消为指定窗口注册的热键
	///
	/// @param hwnd 与 `registerHotKey` 时使用相同的窗口句柄。取消后该窗口将不再收到对应的 `WM_HOTKEY` 消息。
	/// 
	/// 注意：如果没有为该窗口注册热键，调用该函数通常是无害的，但具体行为由实现决定。
	void unregisterHotKey(HWND hwnd);

	/// @brief 热键标识符
	///
	/// 用作 `RegisterHotKey` / `UnregisterHotKey` 的 ID。确保该 ID 与应用中其他用途不冲突。
	static constexpr int HOTKEY_ID = 1;
};

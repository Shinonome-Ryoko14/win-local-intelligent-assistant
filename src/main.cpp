#include <Windows.h>
#include "hotkey/HotKeyManager.h"
#include "core/CommandDispatcher.h"

// 程序入口：Win32 GUI 程序的标准入口函数（替代 main）
// 参数说明：
// - hInstance: 当前应用程序实例句柄
// - hPrevInstance: 旧的实例句柄（Win32 不再使用，始终为 nullptr）
// - lpCmdLine: 命令行参数（C 风格字符串）
// - nCmdShow: 指定窗口如何显示（本程序不创建窗口，通常忽略）
int WINAPI WinMain(
   _In_ HINSTANCE hInstance,
   _In_opt_ HINSTANCE hPrevInstance,
   _In_ LPSTR lpCmdLine,
	_In_ int nCmdShow
) {
    // 创建热键管理器对象，构造时可进行必要初始化
    HotKeyManager hotkey;

    // 注册全局热键：传入 nullptr 表示不绑定到特定窗口（全局热键）
    // 返回 false 则说明注册失败（例如热键冲突或权限问题）
    if (!hotkey.registerHotKey(nullptr)) {
        // 注册失败时弹出错误对话框，提示用户并返回错误码 -1
        MessageBoxA(
            nullptr,
            "Failed to register hotkey.",
            "Assistant Error",
            MB_OK | MB_ICONERROR
        );
        return -1;
    }

    // 初始化命令分发器：准备命令映射、回调等
    CommandDispatcher::init();

    // 消息结构体用于从消息队列取消息
    MSG msg;

    // 主消息循环：GetMessage 会阻塞直到有消息到达或返回 0/负值
    // 循环条件为非零（非 WM_QUIT），因此当收到 WM_QUIT 时循环结束
    while (GetMessage(&msg, nullptr, 0, 0)) {
        // 监听 `WM_HOTKEY` 消息：系统在热键触发时发送该消息
        if (msg.message == WM_HOTKEY) {
            // 将热键的标识（wParam）传给命令分发器执行对应操作
            // 通常 wParam 包含注册热键时指定的 ID（例如 HotKeyManager::HOTKEY_ID）
            CommandDispatcher::dispatch(msg.wParam);
        }
        // 如需处理其他消息，可在此加入更多分支或调用 Translate/DispatchMessage
    }

    // 在退出前注销热键以释放系统资源
    hotkey.unregisterHotKey(nullptr);

    // 返回 0 表示正常退出
    return 0;
}
#include "CommandDispatcher.h"
#include "ICommand.h"
#include "Action/AssistantAction.h"
#include "hotkey/HotKeyManager.h"
#include <unordered_map>
#include <memory>

/*
 静态成员：保存 hotkeyId 到命令对象的映射。
 使用 std::unique_ptr 管理 ICommand 的生命周期，防止内存泄漏。
*/
std::unordered_map< WPARAM, std::unique_ptr<ICommand>> CommandDispatcher::actions;

/*
 初始化分发器：在程序启动或适当时机调用。
 目前实现会注册一个 AssistantAction 到 HotKeyManager::HOTKEY_ID。
 若将来需要更多动作，可在此处添加更多 registerAction 调用。
*/
void CommandDispatcher::init() {
	// 将 HotKeyManager 定义的热键 ID 与具体动作关联
	registerAction(
		HotKeyManager::HOTKEY_ID,
		std::make_unique<AssistantAction>()
	);
}

/*
 根据热键 ID 分发并执行对应命令。
 参数：
   hotkeyId - 收到的热键标识（通常来自窗口消息 WM_HOTKEY）
 行为：
   - 在映射表中查找对应的 ICommand 实例
   - 如果存在则调用其 execute() 方法执行具体操作
   - 如果不存在则静默返回（可扩展为日志或错误处理）
*/
void CommandDispatcher::dispatch(WPARAM hotkeyId) {
	auto it = actions.find(hotkeyId);
	if (it != actions.end()) {
		// 找到对应命令，执行之
		it->second->execute();
	}
	// 未找到命令：当前实现不做任何处理，调用方可自行决定是否记录日志
}

/*
 注册动作到分发器中。
 参数：
   hotkeyId - 用于映射命令的热键 ID
   action - 实现了 ICommand 的命令对象，通过 unique_ptr 传入以转移所有权
 实现细节：
   - 使用 emplace 与 std::move 插入，避免不必要的拷贝
   - 若同一 hotkeyId 已存在，emplace 不会覆盖原有条目；可根据需要改为 insert_or_assign（C++17）或先 erase 再 emplace
*/
void CommandDispatcher::registerAction(
	WPARAM hotkeyId,
	std::unique_ptr<ICommand> action
) {
	actions.emplace(hotkeyId, std::move(action));
}
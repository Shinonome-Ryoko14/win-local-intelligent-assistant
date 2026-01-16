#pragma once
#include <Windows.h>
#include <memory>
#include <unordered_map>

class ICommand; // 前置声明：`ICommand` 是一个命令接口，定义在其它源文件中，至少包含虚析构函数和 `execute()` 方法。

// `CommandDispatcher`：静态工具类，用于将热键 ID 映射到命令并触发执行。
// 设计要点：
// - 所有成员均为静态，表示全局唯一的调度器行为（无实例化）
// - 使用 `WPARAM` 作为热键 ID 的键类型，以便与 Windows 消息（WM_HOTKEY）兼容
// - 使用 `std::unique_ptr<ICommand>` 表示调度器拥有命令对象的唯一所有权
class CommandDispatcher {
public:
	// 初始化调度器。实现可以注册全局热键或执行其它启动时逻辑。
	// 注意：头文件只声明该方法，具体实现应放在对应 .cpp 文件中。
	static void init();

	// 根据热键 ID 分发并执行对应的命令。
	// 参数：
	// - `hotkeyId`：来自 Windows 消息（例如 WM_HOTKEY）的 WPARAM 值，用作查找键。
	// 行为约定：
	// - 如果找到了对应命令，调用其 `execute()` 方法（不移动所有权）。
	// - 如果未找到，应安全返回或记录日志；调用者负责线程/同步语义。
	static void dispatch(WPARAM hotkeyId);

	// 注册一个命令动作并将其所有权转移给调度器。
	// 参数：
	// - `hotkeyId`：用于后续调度的键。
	// - `action`：指向 `ICommand` 的 `unique_ptr`。调用此函数后，调度器负责该对象的生命周期。
	// 注意：
	// - 如果为同一 `hotkeyId` 重复注册，具体行为取决于实现（可能覆盖或拒绝）。实现处应明确处理策略。
	static void registerAction(
		WPARAM hotkeyId,
		std::unique_ptr<ICommand> action
	);

private:
	// 存储热键 ID 到命令对象的映射。使用 `unique_ptr` 确保调度器对命令的唯一所有权。
	// 线程安全提示：该容器本身不是线程安全的；多线程访问时应在实现中添加同步（例如互斥锁）。
	static std::unordered_map<WPARAM, std::unique_ptr<ICommand>> actions;
};

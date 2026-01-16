#include "Action/AssistantAction.h"
#include <Windows.h>

// AssistantAction::execute - ICommand 接口的具体实现
// 该方法在被调用时弹出一个消息框以指示助手被激活。
// 这是一个同步调用：MessageBoxA 会阻塞当前线程，直到用户关闭对话框。
// 覆写说明：AssistantAction 继承自 ICommand，必须实现 void execute()。
void AssistantAction::execute() {
	MessageBoxA(
		nullptr,
		"Assistant Activated(Command Pattern)", // 显示给用户的消息
		"Assistant",                            // 对话框标题
		MB_OK | MB_ICONINFORMATION              // 样式：确定按钮 + 信息图标
	);
}
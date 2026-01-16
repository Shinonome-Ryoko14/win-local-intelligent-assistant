#pragma once

#include "core/ICommand.h" // ICommand 基类

/**
 * @file AssistantAction.h
 * @brief 声明 AssistantAction（ICommand 的具体命令）。
 *
 * 实现请放在对应的 `AssistantAction.cpp` 文件中。
 */
class AssistantAction : public ICommand {
public:
    /// 执行命令（在 .cpp 中实现）
    void execute() override;
};
#pragma once
#include "ICommand.h"
#include "EditorContext.h"

class SetToolModeCommand : public ICommand {
    EditorContext& m_context;
    ToolMode m_mode;
public:
    SetToolModeCommand(EditorContext& ctx, ToolMode mode) : m_context(ctx), m_mode(mode) {}
    void Execute() override { m_context.SetMode(m_mode); }
};
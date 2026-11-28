#pragma once
#include "ICommand.h"
#include "EditorContext.h"

class SetOutlineColorCommand : public ICommand {
    EditorContext& m_context;
    uint32_t m_color;
public:
    SetOutlineColorCommand(EditorContext& ctx, uint32_t color) : m_context(ctx), m_color(color) {}
    void Execute() override { m_context.SetCurrentOutlineColor(m_color); }
};
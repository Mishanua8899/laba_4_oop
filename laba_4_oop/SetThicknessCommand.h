#pragma once
#include "ICommand.h"
#include "EditorContext.h"

class SetThicknessCommand : public ICommand {
    EditorContext& m_context;
    float m_thickness;
public:
    SetThicknessCommand(EditorContext& ctx, float thickness) : m_context(ctx), m_thickness(thickness) {}
    void Execute() override { m_context.SetCurrentThickness(m_thickness); }
};
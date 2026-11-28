#pragma once
#include "ICommand.h"
#include "EditorContext.h"
#include <memory>

enum class ShapeType {
    Circle,
    Rectangle,
    Line,
    Triangle
};

class AddShapeCommand : public ICommand {
private:
    EditorContext& m_context;
    ShapeType m_type;
public:
    
    AddShapeCommand(EditorContext& drawing, ShapeType type);
    void Execute() override;
};
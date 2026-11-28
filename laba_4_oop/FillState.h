#pragma once

#include "IState.h"
#include "Application.h"
#include "CompositeShape.h"
#include "Drawing.h"
#include "EditorContext.h"
#include "IShape.h"

class EditorContext;
class CompositeDrawing;

class FillState : public IState {
private:
    EditorContext& m_context;
    CompositeDrawing& m_drawing;

public:
    FillState(EditorContext& ctx, CompositeDrawing& drawing);

    void OnMouseDown(const CPoint& pos, bool isShift) override;
    void OnMouseMove(const CPoint& pos) override;
    void OnMouseUp() override;
};
#pragma once

#include "IState.h"

class SelectionManager;
class EditorContext;

class DragAndDropState : public IState {
private:
    SelectionManager& m_selectionManager;
    EditorContext& m_context;

public:
    explicit DragAndDropState(SelectionManager& mgr, EditorContext& m_context);

    void OnMouseDown(const CPoint& pos, bool isShift) override;
    void OnMouseMove(const CPoint& pos) override;
    void OnMouseUp() override;
};
#include "DragAndDropState.h"
#include "SelectionManager.h"
#include "EditorContext.h"


DragAndDropState::DragAndDropState(SelectionManager& mgr, EditorContext& cnx)
    : m_selectionManager(mgr),
    m_context(cnx)
{
}

void DragAndDropState::OnMouseDown(const CPoint& pos, bool isShift)
{
    m_selectionManager.HandleMouseClick(pos, isShift);
}

void DragAndDropState::OnMouseMove(const CPoint& pos)
{
    if (m_selectionManager.IsDragging() && !m_context.IsDraggingHistorySaved())
    {
        m_context.SetDraggingHistorySaved(true);
    }
    m_selectionManager.HandleMouseMove(pos);
}

void DragAndDropState::OnMouseUp()
{
    const bool wasDragging = m_context.IsDraggingHistorySaved();

    m_selectionManager.HandleMouseRelease();   

    if (wasDragging)
    {
        m_context.GetHistory().SaveState(
            m_context.GetDrawing(),
            m_context.GetSelectionManager().GetSelectionSnapshot()
        );
        m_context.SetDraggingHistorySaved(false);
    }
}
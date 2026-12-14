#include "HistoryManager.h"
#include "Drawing.h"

void HistoryManager::SaveState(const CompositeDrawing& drawing, const SelectionSnapshot& selection)
{
    if (m_currentState)
        m_undoStack.push_back(std::move(m_currentState));

    m_currentState = drawing.Save(selection);
    m_redoStack.clear();
}

const Memento* HistoryManager::Undo(CompositeDrawing& drawing)
{
    if (m_undoStack.empty())
        return nullptr;

    m_redoStack.push_back(std::move(m_currentState));

    m_currentState = std::move(m_undoStack.back());
    m_undoStack.pop_back();

    drawing.Restore(*m_currentState);
    return m_currentState.get();   
}

const Memento* HistoryManager::Redo(CompositeDrawing& drawing)
{
    if (m_redoStack.empty())
        return nullptr;

    m_undoStack.push_back(std::move(m_currentState));
    m_currentState = std::move(m_redoStack.back());
    m_redoStack.pop_back();

    drawing.Restore(*m_currentState);
    return m_currentState.get();
}
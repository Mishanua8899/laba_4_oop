// HistoryManager.cpp
#include "HistoryManager.h"
#include "Drawing.h" // Ваш CompositeDrawing

void HistoryManager::SaveState(const CompositeDrawing& drawing) {
    // Предполагается, что в CompositeDrawing есть метод Save()
    m_history.push(drawing.Save());
}

bool HistoryManager::CanUndo() const {
    return !m_history.empty();
}

void HistoryManager::Undo(CompositeDrawing& drawing) {
    if (m_history.empty()) return;

    auto memento = std::move(m_history.top());
    m_history.pop();

    // Предполагается, что в CompositeDrawing есть метод Restore(memento)
    drawing.Restore(*memento);
}

void HistoryManager::Clear() {
    while (!m_history.empty()) m_history.pop();
}
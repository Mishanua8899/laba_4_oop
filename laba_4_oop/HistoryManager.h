#pragma once
#include <deque>
#include <memory>
#include "Memento.h"
#include "Constants.h"

class CompositeDrawing;

class HistoryManager {
public:
    static constexpr size_t kDefaultMaxStates = Constants::MAX_STATES_IN_HISTORY;

    explicit HistoryManager(size_t maxStates = kDefaultMaxStates)
        : m_maxStates(maxStates) {
    }

    bool CanUndo() const;
    bool CanRedo() const;
    void SaveState(const CompositeDrawing& drawing, const std::set<size_t>& selectedIndices);
    std::set<size_t> Undo(CompositeDrawing& drawing);   
    std::set<size_t> Redo(CompositeDrawing& drawing);
    void Clear();
    size_t MaxStates() const { return m_maxStates; }
    void SetMaxStates(size_t maxStates);
    size_t Size() const { return m_history.size(); }

private:
    std::deque<std::unique_ptr<Memento>> m_history;
    size_t currentState = 0;  
    size_t m_maxStates;
};
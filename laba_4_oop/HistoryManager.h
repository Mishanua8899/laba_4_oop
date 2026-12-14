#pragma once
#include "Memento.h"
#include <memory>
#include <vector>

class CompositeDrawing;

class HistoryManager
{
public:
	void SaveState(const CompositeDrawing& drawing, const SelectionSnapshot& selection);
	const Memento* Undo(CompositeDrawing& drawing);
	const Memento* Redo(CompositeDrawing& drawing);

	bool CanUndo() const { return !m_undoStack.empty(); }
	bool CanRedo() const { return !m_redoStack.empty(); }

	std::unique_ptr<Memento>& CurrentState() { return m_currentState; }

private:
	std::unique_ptr<Memento> m_currentState;
	std::vector<std::unique_ptr<Memento>> m_undoStack;
	std::vector<std::unique_ptr<Memento>> m_redoStack;
};
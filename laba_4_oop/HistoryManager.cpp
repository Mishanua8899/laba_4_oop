#include "HistoryManager.h"
#include "Drawing.h"

void HistoryManager::SaveState(const CompositeDrawing& drawing, const std::set<size_t>& selectedIndices)
{
	if (m_maxStates == 0)
		return;

	while (!m_history.empty() && m_history.size() > currentState + 1)
	{
		m_history.pop_back();
	}

	m_history.push_back(drawing.Save(selectedIndices));

	while (m_history.size() > m_maxStates)
	{
		m_history.pop_front();
		if (currentState > 0)
			--currentState;
	}

	currentState = m_history.size() - 1;
}

bool HistoryManager::CanUndo() const
{
	return currentState > 0;
}

bool HistoryManager::CanRedo() const
{
	return currentState + 1 < m_history.size();
}

std::set<size_t> HistoryManager::Undo(CompositeDrawing& drawing)
{
	if (!CanUndo()) return {};
	--currentState;
	drawing.Restore(*m_history[currentState]);
	return m_history[currentState]->GetSelectedIndices();
}
std::set<size_t> HistoryManager::Redo(CompositeDrawing& drawing)
{
	if (!CanRedo()) return {};
	++currentState;
	drawing.Restore(*m_history[currentState]);
	return m_history[currentState]->GetSelectedIndices();
}
void HistoryManager::Clear()
{
	m_history.clear();
	currentState = 0;
}

void HistoryManager::SetMaxStates(size_t maxStates)
{
	m_maxStates = maxStates;
	while (m_history.size() > m_maxStates)
	{
		m_history.pop_front();
		if (currentState > 0)
			--currentState;
	}
	if (!m_history.empty() && currentState >= m_history.size())
	{
		currentState = m_history.size() - 1;
	}
}
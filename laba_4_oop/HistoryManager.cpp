#include "HistoryManager.h"
#include "Drawing.h"
#include <algorithm>

void HistoryManager::SaveState(const CompositeDrawing& drawing)
{
	if (m_maxStates == 0)
		return;

	if (m_history.size() >= m_maxStates)
	{
		m_history.pop_front();
	}
	m_history.push_back(drawing.Save());
}

bool HistoryManager::CanUndo() const
{
	return !m_history.empty();
}

void HistoryManager::Undo(CompositeDrawing& drawing)
{
	if (m_history.empty())
		return;

	auto memento = std::move(m_history.back());
	m_history.pop_back();

	drawing.Restore(*memento);
}

void HistoryManager::Clear()
{
	m_history.clear();
}

void HistoryManager::SetMaxStates(size_t maxStates)
{
	m_maxStates = maxStates;
	while (m_history.size() > m_maxStates)
	{
		m_history.pop_front();
	}
}


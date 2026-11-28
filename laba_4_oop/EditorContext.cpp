#include "EditorContext.h"
#include "CPoint.h"
#include "DragAndDropState.h"
#include "Drawing.h"
#include "FillState.h"
#include "IState.h"
#include "SelectionManager.h"

EditorContext::EditorContext(SelectionManager& selMgr, CompositeDrawing& drawing)
	: m_selMgr(selMgr)
	, m_drawing(drawing)
	, m_currentFillColor(0xFFFFFFFF)
	, m_currentOutlineColor(0x000000FF)
	, m_currentThickness(1.0f)
{
	SetMode(ToolMode::DragAndDrop);
}

EditorContext::~EditorContext() = default;

void EditorContext::SetMode(ToolMode mode)
{
	switch (mode)
	{
	case ToolMode::DragAndDrop:
		m_currentState = std::make_unique<DragAndDropState>(m_selMgr, *this);
		break;
	case ToolMode::Fill:
		m_currentState = std::make_unique<FillState>(*this, m_drawing);
		break;
	}
}

uint32_t EditorContext::GetCurrentFillColor() const
{
	return m_currentFillColor;
}

void EditorContext::SetCurrentFillColor(uint32_t color)
{
	m_currentFillColor = color;
}

uint32_t EditorContext::GetCurrentOutlineColor() const
{
	return m_currentOutlineColor;
}

float EditorContext::GetCurrentThickness() const
{
	return m_currentThickness;
}

void EditorContext::HandleMouseDown(const CPoint& pos, bool isShift)
{
	if (m_currentState)
	{
		m_currentState->OnMouseDown(pos, isShift);
	}
}

void EditorContext::HandleMouseUp()
{
	if (m_currentState)
	{
		m_currentState->OnMouseUp();
	}
}

SelectionManager& EditorContext::GetSelectionManager()
{
	return m_selMgr;
}

CompositeDrawing& EditorContext::GetDrawing()
{
    return m_drawing;
}

void EditorContext::HandleMouseMove(const CPoint& pos)
{
    if (m_currentState)
    {
        m_currentState->OnMouseMove(pos);
    }
}

void EditorContext::SetCurrentOutlineColor(uint32_t color)
{
    m_currentOutlineColor = color;
}

void EditorContext::SetCurrentThickness(float thickness)
{
    m_currentThickness = thickness;
}
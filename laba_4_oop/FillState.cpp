#include "FillState.h"
#include "StyleVisitor.h"

FillState::FillState(EditorContext& ctx, CompositeDrawing& drawing)
	: m_context(ctx)
	, m_drawing(drawing)
{
	Application::GetInstance().GetEditorContext().GetSelectionManager().ClearSelectedShapes();
}

void FillState::OnMouseDown(const CPoint& pos, bool isShift)
{
	for (int i = static_cast<int>(m_drawing.GetCountShapes()) - 1; i >= 0; --i)
	{
		IShape* shape = m_drawing.GetShape(i);
		if (shape && shape->IsInside(pos))
		{
			m_context.GetHistory().SaveState(m_drawing);

			StyleVisitor styleVisitor(
				m_context.GetCurrentFillColor(),
				m_context.GetCurrentOutlineColor(),
				m_context.GetCurrentThickness()
			);

			shape->Accept(styleVisitor);

			break;
		}
	}
}

void FillState::OnMouseMove(const CPoint& /*pos*/)
{
}

void FillState::OnMouseUp()
{
}
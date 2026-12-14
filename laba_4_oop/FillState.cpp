#include "FillState.h"
#include "SetOutlineColorVisitor.h"
#include "SetOutlineThicknessVisitor.h"
#include "SetFillColorVisitor.h"

FillState::FillState(EditorContext& ctx, CompositeDrawing& drawing)
	: m_context(ctx)
	, m_drawing(drawing)
{
	Application::GetInstance().GetEditorContext().GetSelectionManager().ClearSelectedShapes();
}

void FillState::OnMouseDown(const CPoint& pos, bool /*isShift*/)
{
    for (int i = static_cast<int>(m_drawing.GetCountShapes()) - 1; i >= 0; --i)
    {
        IShape* shape = m_drawing.GetShape(i);
        if (!shape || !shape->IsInside(pos)) continue;

        SetFillColorVisitor fillVistor(m_context.GetCurrentFillColor());
        SetOutlineColorVisitor outlineVistor(m_context.GetCurrentOutlineColor());
        SetOutlineThicknessVisitor thickVistor(m_context.GetCurrentThickness());

        shape->Accept(fillVistor);
        shape->Accept(outlineVistor);
        shape->Accept(thickVistor);

        m_context.GetHistory().SaveState(
            m_context.GetDrawing(),
            m_context.GetSelectionManager().GetSelectionSnapshot()
        );

        break;
    }
}

void FillState::OnMouseMove(const CPoint& /*pos*/)
{
}

void FillState::OnMouseUp()
{
}
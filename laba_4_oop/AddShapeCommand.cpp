#include "AddShapeCommand.h"
#include "CCircle.h"
#include "CLineSegment.h"
#include "CRectangle.h"
#include "CTriangle.h"
#include "Drawing.h"

AddShapeCommand::AddShapeCommand(EditorContext& context, ShapeType type)
	: m_context(context)
	, m_type(type)
{
}

void AddShapeCommand::Execute()
{
	CPoint spawnPoint = { 400.0f, 200.0f };
	std::unique_ptr<IShape> newShape = nullptr;

	uint32_t fillColor = m_context.GetCurrentFillColor();
	uint32_t outlineColor = m_context.GetCurrentOutlineColor();
	float thickness = m_context.GetCurrentThickness();

	switch (m_type)
	{
	case ShapeType::Circle:
		newShape = std::make_unique<CCircle>(CPoint(spawnPoint.x, spawnPoint.y), 20.0, outlineColor, fillColor);
		break;
	case ShapeType::Rectangle:
		newShape = std::make_unique<CRectangle>(CPoint(spawnPoint.x, spawnPoint.y), 100.0, 50.0, outlineColor, fillColor);
		break;
	case ShapeType::Line:
		newShape = std::make_unique<CLineSegment>(CPoint(spawnPoint.x, spawnPoint.y), CPoint(spawnPoint.x - 25, spawnPoint.y - 25), outlineColor);
		break;
	case ShapeType::Triangle:
		newShape = std::make_unique<CTriangle>(CPoint(spawnPoint.x, spawnPoint.y), CPoint(spawnPoint.x + 25, spawnPoint.y + 25), CPoint(spawnPoint.x + 50, spawnPoint.y), outlineColor, fillColor);
		break;
	}

	if (newShape)
	{
		m_context.GetDrawing().PushShape(std::move(newShape));
	}
}
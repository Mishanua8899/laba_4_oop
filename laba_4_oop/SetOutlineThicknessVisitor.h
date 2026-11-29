#pragma once
#pragma once
#include "CCircle.h"
#include "CLineSegment.h"
#include "CRectangle.h"
#include "CTriangle.h"


class SetOutlineThicknessVisitor : public IShapeVisitor
{
public:
	explicit SetOutlineThicknessVisitor(float thickness)
		: m_thickness(thickness)
	{
	}

	void Visit(CCircle& circle) override { circle.SetOutlineThickness(m_thickness); }
	void Visit(CRectangle& rectangle) override { rectangle.SetOutlineThickness(m_thickness); }
	void Visit(CTriangle& triangle) override { triangle.SetOutlineThickness(m_thickness); }
	void Visit(CLineSegment& line) override { line.SetOutlineThickness(m_thickness); }
	void Visit(CompositeShape& composite) override { composite.SetOutlineThickness(m_thickness); }

private:
	float m_thickness;
};
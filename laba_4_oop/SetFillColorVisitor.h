#pragma once
#include "CCircle.h"
#include "CLineSegment.h"
#include "CRectangle.h"
#include "CTriangle.h"

class SetFillColorVisitor : public IShapeVisitor
{
public:
	explicit SetFillColorVisitor(uint32_t color)
		: m_color(color)
	{
	}

	void Visit(CCircle& circle) override { circle.SetFillColor(m_color); }
	void Visit(CRectangle& rectangle) override { rectangle.SetFillColor(m_color); }
	void Visit(CTriangle& triangle) override { triangle.SetFillColor(m_color); }
	void Visit(CLineSegment&) override {}
	void Visit(CompositeShape& composite) override { composite.SetFillColor(m_color); }

private:
	uint32_t m_color;
};
#pragma once
#include "CCircle.h"
#include "CRectangle.h"
#include "CTriangle.h"
#include "CLineSegment.h"

class SetOutlineColorVisitor : public IShapeVisitor
{
public:
    explicit SetOutlineColorVisitor(uint32_t color) : m_color(color) {}

    void Visit(CCircle& circle) override { circle.SetOutlineColor(m_color); }
    void Visit(CRectangle& rectangle) override { rectangle.SetOutlineColor(m_color); }
    void Visit(CTriangle& triangle) override { triangle.SetOutlineColor(m_color); }
    void Visit(CLineSegment& line) override { line.SetOutlineColor(m_color); }
    void Visit(CompositeShape& composite) override { composite.SetOutlineColor(m_color); }

private:
    uint32_t m_color;
};
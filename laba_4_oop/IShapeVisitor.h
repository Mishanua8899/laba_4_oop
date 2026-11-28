#pragma once


class CCircle;
class CRectangle;
class CTriangle;
class CLineSegment;
class CompositeShape;

class IShapeVisitor {
public:
    virtual ~IShapeVisitor() = default;

    virtual void Visit(CCircle& circle) = 0;
    virtual void Visit(CRectangle& rectangle) = 0;
    virtual void Visit(CTriangle& triangle) = 0;
    virtual void Visit(CLineSegment& line) = 0;
    virtual void Visit(CompositeShape& composite) = 0;
};

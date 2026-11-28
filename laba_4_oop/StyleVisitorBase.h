#pragma once
#include "IShapeVisitor.h"
#include "CompositeShape.h"

class StyleVisitorBase : public IShapeVisitor
{
public:
    void Visit(CompositeShape& composite) override
    {
        for (auto& child : composite.GetChildren())
            child->Accept(*this);
    }
};
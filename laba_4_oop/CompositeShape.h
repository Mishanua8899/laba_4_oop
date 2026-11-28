#pragma once
#include "IShape.h"
#include <vector>
#include <memory>
#include <algorithm>

class CompositeShape : public IShape {
public:
    void AddChild(std::unique_ptr<IShape> child);
    std::vector<std::unique_ptr<IShape>> ExtractChildren();
    std::vector<std::unique_ptr<IShape>>& GetChildren() { return m_children; };

    bool IsInside(const CPoint& point) const override;
    sf::FloatRect GetBoundingBox() const override;
    void Move(float dx, float dy) override;

    std::string GetShapeType() const override;
    double GetArea() const override;
    double GetPerimeter() const override;
    std::string ToString() const override;
    float GetOutlineThickness() const override { return 1.f; };

    bool IsComposite() const override;
    const std::vector<std::unique_ptr<IShape>>& GetChildren() const;

    std::unique_ptr<IShapeAdapter> CreateAdapter() const override;

    void SetOutlineColor(uint32_t color) override {};
    void SetFillColor(uint32_t color) override {};
    void SetOutlineThickness(float thickness) override {};

    std::unique_ptr<IShape> Clone() const override;

    void Accept(IShapeVisitor& visitor) override;
private:
    std::vector<std::unique_ptr<IShape>> m_children;
};
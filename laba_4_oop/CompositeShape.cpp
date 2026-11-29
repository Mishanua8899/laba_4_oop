#include "CompositeShape.h"
#include "SFMLCompositeShapeAdapter.h"
#include "Constants.h"

void CompositeShape::AddChild(std::unique_ptr<IShape> child)
{
	m_children.push_back(std::move(child));
}

std::vector<std::unique_ptr<IShape>> CompositeShape::ExtractChildren()
{
	std::vector<std::unique_ptr<IShape>> result = std::move(m_children);
	m_children.clear();
	return result;
}



bool CompositeShape::IsInside(const CPoint& point) const
{
	return std::any_of(m_children.begin(), m_children.end(),
		[&](const auto& child) {
			return child->IsInside(point);
		});
}

sf::FloatRect CompositeShape::GetBoundingBox() const
{
	if (m_children.empty())
		return sf::FloatRect();

	sf::FloatRect bounds = m_children[0]->GetBoundingBox();
	for (size_t i = 1; i < m_children.size(); ++i)
	{
		sf::FloatRect childBounds = m_children[i]->GetBoundingBox();
		float left = std::min(bounds.position.x, childBounds.position.x);
		float top = std::min(bounds.position.y, childBounds.position.y);
		float right = std::max(bounds.position.x + bounds.size.x, childBounds.position.x + childBounds.size.x);
		float bottom = std::max(bounds.position.y + bounds.size.y, childBounds.position.y + childBounds.size.y);
		bounds = sf::FloatRect(sf::Vector2(left, top), sf::Vector2(right - left, bottom - top));
	}
	return bounds;
}

std::string CompositeShape::ToString() const
{
	return Constants::COMPOSITE_SHAPE_INFO + std::to_string(m_children.size()) + Constants::COMPOSITE_SHAPE_ITEMS;
}

void CompositeShape::Move(float dx, float dy)
{
	for (auto& child : m_children)
	{
		child->Move(dx, dy);
	}
}

double CompositeShape::GetArea() const
{
	double area = 0;
	for (const auto& c : m_children)
		area += c->GetArea();
	return area;
}

std::string CompositeShape::GetShapeType() const
{
	return Constants::TYPE_COMPOSITE;
}

double CompositeShape::GetPerimeter() const
{
	return 0;
}

bool CompositeShape::IsComposite() const
{
	return true;
}

const std::vector<std::unique_ptr<IShape>>& CompositeShape::GetChildren() const
{
	return m_children;
}

std::unique_ptr<IShapeAdapter> CompositeShape::CreateAdapter() const
{
	return std::make_unique<SFMLCompositeShapeAdapter>();
}

std::unique_ptr<IShape> CompositeShape::Clone() const
{
	auto clonedComposite = std::make_unique<CompositeShape>();
	for (const auto& child : m_children)
	{
		clonedComposite->AddChild(child->Clone());
	}
	return clonedComposite;
}

void CompositeShape::SetOutlineColor(uint32_t color)
{
	for (auto& child : m_children)
		child->SetOutlineColor(color);
}

void CompositeShape::SetFillColor(uint32_t color)
{
	for (auto& child : m_children)
		child->SetFillColor(color);
}

void CompositeShape::SetOutlineThickness(float thickness)
{
	for (auto& child : m_children)
		child->SetOutlineThickness(thickness);
}

void CompositeShape::Accept(IShapeVisitor& visitor)
{
	visitor.Visit(*this);
}
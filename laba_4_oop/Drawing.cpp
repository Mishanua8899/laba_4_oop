#include "Drawing.h"
#include "Constants.h"
#include <string>

CompositeDrawing::CompositeDrawing(std::vector<std::unique_ptr<IShape>> shapes)
{
	this->m_shapes = std::move(shapes);
}

void CompositeDrawing::PushShape(std::unique_ptr<IShape> shape)
{
	if (shape)
	{
		m_shapes.push_back(std::move(shape));
	}
}

std::size_t CompositeDrawing::GetCountShapes() const noexcept
{
	return m_shapes.size();
}

const IShape* CompositeDrawing::GetShape(std::size_t index) const
{
	if (index >= m_shapes.size())
	{
		throw std::out_of_range(Constants::OUT_OF_RANGE_MESSAGE_DRAWING);
	}
	return m_shapes[index].get();
}

IShape* CompositeDrawing::GetShape(std::size_t index)
{
	if (index >= m_shapes.size())
	{
		throw std::out_of_range(Constants::OUT_OF_RANGE_MESSAGE_DRAWING);
	}
	return m_shapes[index].get();
}

std::unique_ptr<IShape> CompositeDrawing::ExtractShape(const IShape* shapePtr)
{
	for (auto it = m_shapes.begin(); it != m_shapes.end(); ++it)
	{
		if (it->get() == shapePtr)
		{
			std::unique_ptr<IShape> extracted = std::move(*it);
			m_shapes.erase(it);
			return extracted;
		}
	}
	return nullptr;
}

std::unique_ptr<Memento> CompositeDrawing::Save(const SelectionSnapshot& selectedIndices) const
{
	std::vector<std::unique_ptr<IShape>> clonedShapes;
	for (const auto& shape : m_shapes) clonedShapes.push_back(shape->Clone());
	return std::make_unique<Memento>(std::move(clonedShapes), selectedIndices);
}

void CompositeDrawing::Restore(const Memento& memento)
{
	m_shapes.clear();
	for (const auto& shape : memento.GetState())
	{
		m_shapes.push_back(shape->Clone());
	}
}

void CompositeDrawing::ReplaceShapes(std::vector<std::unique_ptr<IShape>> shapes)
{
	m_shapes = std::move(shapes);
}
#include "SelectionManager.h"
#include "Constants.h"
#include <iostream>
/* для композитной фигуры сделать сет аутлайна цвета и тд */
void SelectionManager::HandleMouseClick(const CPoint& clickPos, bool isShiftPressed)
{
	m_ungrouped = false;
	IShape* clickedShape = FindShapeAt(clickPos);

	if (clickedShape)
	{
		if (isShiftPressed)
		{
			if (m_selectedShapes.count(clickedShape))
			{
				m_selectedShapes.erase(clickedShape);
			}
			else
			{
				m_selectedShapes.insert(clickedShape);
			}
		}
		else
		{
			m_selectedShapes.clear();
			m_selectedShapes.insert(clickedShape);
		}
		StartDrag(clickPos);
	}
	else
	{
		if (!isShiftPressed)
		{
			m_selectedShapes.clear();
		}
	}
}

void SelectionManager::SetCanvasBounds(const sf::FloatRect& bounds)
{
	m_canvasBounds = bounds;
	m_hasCanvasBounds = true;
}

void SelectionManager::HandleMouseMove(const CPoint& currentPos)
{
	if (m_isDragging && !m_selectedShapes.empty())
	{
		float dx = currentPos.x - m_lastMousePos.x;
		float dy = currentPos.y - m_lastMousePos.y;

		if (m_hasCanvasBounds)
		{
			sf::FloatRect bounds = GetSelectionBounds();

			float minX = m_canvasBounds.position.x - bounds.position.x;
			float maxX = (m_canvasBounds.position.x + m_canvasBounds.size.x) - (bounds.position.x + bounds.size.x);

			float minY = m_canvasBounds.position.y - bounds.position.y;
			float maxY = (m_canvasBounds.position.y + m_canvasBounds.size.y) - (bounds.position.y + bounds.size.y);

			dx = std::max(minX, std::min(dx, maxX));
			dy = std::max(minY, std::min(dy, maxY));
		}

		for (auto* shape : m_selectedShapes)
		{
			shape->Move(dx, dy);
		}
		m_lastMousePos = currentPos;
	}
}

void SelectionManager::HandleMouseRelease()
{
	m_isDragging = false;
}

std::set<size_t> SelectionManager::GetSelectedIndices() const
{
	std::set<size_t> result;
	for (size_t i = 0; i < m_drawing.GetCountShapes(); ++i)
	{
		IShape* shape = m_drawing.GetShape(i);
		if (m_selectedShapes.count(shape))
			result.insert(i);
	}
	return result;
}

void SelectionManager::SetSelectedIndices(const std::set<size_t>& indices)
{
	m_selectedShapes.clear();
	m_ungrouped = false;
	for (size_t i : indices)
	{
		if (i >= m_drawing.GetCountShapes())
			continue;
		m_selectedShapes.insert(m_drawing.GetShape(i));
	}
}

SelectionSnapshot SelectionManager::GetSelectionSnapshot() const
{
	return { GetSelectedIndices(), m_ungrouped };
}

void SelectionManager::ApplySelectionSnapshot(const SelectionSnapshot& snapshot)
{
	/*std::cout << "ApplySnapshot: ungrouped=" << snapshot.ungrouped
		<< ", indices_count=" << snapshot.indices.size() << std::endl;
	std::cout << "Indices:";
	for (size_t i : snapshot.indices)
	{
		std::cout << " " << i;
	}
	std::cout << std::endl;
	*/
	m_selectedShapes.clear();
	m_ungrouped = snapshot.ungrouped; 

	for (size_t i : snapshot.indices)
	{
		if (i < m_drawing.GetCountShapes())
		{
			m_selectedShapes.insert(m_drawing.GetShape(i));
		}
	}
}

void SelectionManager::GroupSelected()
{
	if (m_selectedShapes.size() < 2)
		return;

	auto composite = std::make_unique<CompositeShape>();
	std::vector<IShape*> toRemove(m_selectedShapes.begin(), m_selectedShapes.end());

	for (auto* shapePtr : toRemove)
	{
		auto extracted = m_drawing.ExtractShape(shapePtr);
		if (extracted)
		{
			composite->AddChild(std::move(extracted));
		}
	}

	m_drawing.PushShape(std::move(composite));
	m_selectedShapes.clear();
	m_selectedShapes.insert(m_drawing.GetShape(m_drawing.GetCountShapes() - 1));
	m_ungrouped = false;
}

void SelectionManager::UngroupSelected()
{
	if (m_selectedShapes.size() != 1)
		return;

	IShape* selected = *m_selectedShapes.begin();
	if (!selected->IsComposite())
		return;

	auto compositePtr = dynamic_cast<CompositeShape*>(selected);
	auto extractedComposite = m_drawing.ExtractShape(selected);

	if (extractedComposite)
	{
		auto children = compositePtr->ExtractChildren();
		m_selectedShapes.clear();
		for (auto& child : children)
		{
			IShape* childPtr = child.get();
			m_drawing.PushShape(std::move(child));
			m_selectedShapes.insert(childPtr);
		}
		m_ungrouped = true;
	}
}

void SelectionManager::ClearSelectedShapes()
{
	m_selectedShapes.clear();
	m_ungrouped = false;
}

void SelectionManager::SetUngrouped(bool value)
{
	m_ungrouped = value;
}

sf::FloatRect SelectionManager::GetSelectionBounds()
{
	if (m_selectedShapes.empty())
		return sf::FloatRect() ;
	auto it = m_selectedShapes.begin();
	sf::FloatRect bounds = (*it)->GetBoundingBox();
	++it;
	for (; it != m_selectedShapes.end(); ++it)
	{
		sf::FloatRect childBounds = (*it)->GetBoundingBox();
		float left = std::min(bounds.position.x, childBounds.position.x);
		float top = std::min(bounds.position.y, childBounds.position.y);
		float right = std::max(bounds.position.x + bounds.size.x, childBounds.position.x + childBounds.size.x);
		float bottom = std::max(bounds.position.y + bounds.size.y, childBounds.position.y + childBounds.size.y);
		bounds = sf::FloatRect(sf::Vector2(left, top), sf::Vector2(right - left, bottom - top));
	}
	return bounds;
}

std::vector<sf::FloatRect> SelectionManager::GetSelectionBoxes()
{
	if (m_selectedShapes.empty())
		return {};

	if (m_ungrouped)
	{
		std::vector<sf::FloatRect> boxes;
		boxes.reserve(m_selectedShapes.size());
		for (auto* shape : m_selectedShapes)
			boxes.push_back(shape->GetBoundingBox());
		return boxes;
	}

	return { GetSelectionBounds() };  
}

const std::set<IShape*>& SelectionManager::GetSelectedShapes()
{
	return m_selectedShapes;
}

void SelectionManager::StartDrag(const CPoint& pos)
{
	m_isDragging = true;
	m_lastMousePos = pos;
}

IShape* SelectionManager::FindShapeAt(const CPoint& point)
{
	for (int i = m_drawing.GetCountShapes() - 1; i >= 0; --i)
	{
		IShape* shape = m_drawing.GetShape(i);
		if (shape->IsInside(point))
			return shape;
	}
	return nullptr;
}

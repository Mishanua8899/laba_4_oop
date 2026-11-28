#include "CLineSegment.h"
#include "Constants.h"
#include "SFMLLineAdapter.h"
#include <cmath>
#include <iomanip>
#include <sstream>

double roundToHundredths(double value);

CLineSegment::CLineSegment(CPoint startPoint, CPoint endPoint, uint32_t outlineColor)
{
	this->m_endPoint = endPoint;
	this->m_startPoint = startPoint;

	this->m_outlineColor = outlineColor;
}

double CLineSegment::GetArea() const
{
	return 0.0;
}

double CLineSegment::GetPerimeter() const
{
	double result = std::hypot(m_endPoint.x - m_startPoint.x, m_endPoint.y - m_startPoint.y);
	return roundToHundredths(result);
}

/*uint32_t CLineSegment::GetOutlineColor() const
{
	return outlineColor;
}*/

CPoint CLineSegment::GetStartPoint() const
{
	return m_startPoint;
}

CPoint CLineSegment::GetEndPoint() const
{
	return m_endPoint;
}

float CLineSegment::GetOutlineThickness() const
{
	return m_outlineThickness;
}

std::string CLineSegment::ToString() const
{
	std::ostringstream oss;
	oss << Constants::TYPE_LINE << ":" << Constants::START_POINT << "(" << m_startPoint.x << ", " << m_startPoint.y << ")"
		<< ", " << Constants::END_POINT << " (" << m_endPoint.x << ", " << m_endPoint.y << ")"
		<< Constants::AREA_INFO << GetArea()
		<< Constants::PERIMETR_INFO << GetPerimeter()
		<< Constants::OUTLINECOLOR_INFO << std::hex << std::setfill('0') << std::setw(Constants::HALFBITES_COUNT) << (m_outlineColor & Constants::RGBMask);
	return oss.str();
}

std::string CLineSegment::GetShapeType() const
{
	return Constants::TYPE_LINE;
}

sf::FloatRect CLineSegment::GetBoundingBox() const
{
	float left = std::min(m_startPoint.x, m_endPoint.x);
	float top = std::min(m_startPoint.y, m_endPoint.y);
	float width = std::abs(m_startPoint.x - m_endPoint.x);
	float height = std::abs(m_startPoint.y - m_endPoint.y);

	return sf::FloatRect(sf::Vector2(left, top), sf::Vector2(width, height));
}

void CLineSegment::Move(float dx, float dy)
{
	m_startPoint.x += dx;
	m_startPoint.y += dy;
	m_endPoint.x += dx;
	m_endPoint.y += dy;
}

bool CLineSegment::IsInside(const CPoint& point) const
{

	const float selectionThreshold = 5.0f;
	const float thresholdSq = selectionThreshold * selectionThreshold;

	float dx = m_endPoint.x - m_startPoint.x;
	float dy = m_endPoint.y - m_startPoint.y;

	float lengthSq = dx * dx + dy * dy;

	if (lengthSq == 0.0f)
	{
		float distSq = (point.x - m_startPoint.x) * (point.x - m_startPoint.x) + (point.y - m_startPoint.y) * (point.y - m_startPoint.y);
		return distSq <= thresholdSq;
	}

	float t = ((point.x - m_startPoint.x) * dx + (point.y - m_startPoint.y) * dy) / lengthSq;

	t = std::max(0.0f, std::min(1.0f, t));

	float closestX = m_startPoint.x + t * dx;
	float closestY = m_startPoint.y + t * dy;

	float distSq = (point.x - closestX) * (point.x - closestX) + (point.y - closestY) * (point.y - closestY);

	return distSq <= thresholdSq;
}

std::unique_ptr<IShapeAdapter> CLineSegment::CreateAdapter() const
{
	return std::make_unique<SFMLLineAdapter>();
}

void CLineSegment::SetOutlineColor(uint32_t color)
{
	m_outlineColor = color;
}

void CLineSegment::SetOutlineThickness(float thickness)
{
	m_outlineThickness = thickness;
}

std::unique_ptr<IShape> CLineSegment::Clone() const
{
	return std::make_unique<CLineSegment>(*this);
}

void CLineSegment::Accept(IShapeVisitor& visitor)
{
	visitor.Visit(*this);
}

/*void CLineSegment::Draw(ICanvas& canvas) const {
	line.setPrimitiveType(sf::PrimitiveType::Lines);

	sf::Vertex startVertex;
	startVertex.position = sf::Vector2f(static_cast<float>(startPoint.x), static_cast<float>(startPoint.y));
	startVertex.color = sf::Color((outlineColor << 8) | 0x000000FF);

	sf::Vertex endVertex;
	endVertex.position = sf::Vector2f(static_cast<float>(endPoint.x), static_cast<float>(endPoint.y));
	endVertex.color = sf::Color((outlineColor << 8) | 0x000000FF);

	line.append(startVertex);
	line.append(endVertex);

	canvas.Draw(line);
}*/

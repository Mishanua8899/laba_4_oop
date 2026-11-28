#include "CCircle.h"
#include "Constants.h"
#include "SFMLCircleAdapter.h"
#include <cmath>
#include <iomanip>
#include <sstream>

double roundToHundredths(double value)
{
	return std::round(value * 100.0) / 100.0;
}

CCircle::CCircle(CPoint center, double radius, uint32_t outlineColor, uint32_t fillColor)
{
	this->m_center = center;
	this->m_radius = radius;
	this->m_outlineColor = outlineColor;
	this->m_fillColor = fillColor;
}

double CCircle::GetArea() const
{
	double result = Constants::PI * m_radius * m_radius;
	return roundToHundredths(result);
}

double CCircle::GetPerimeter() const
{
	double result = 2 * Constants::PI * m_radius;
	return roundToHundredths(result);
}

std::string CCircle::ToString() const
{
	std::ostringstream oss;
	oss << Constants::TYPE_CIRCLE << ": center (" << m_center.x << ", " << m_center.y << ")"
		<< ", radius=" << m_radius
		<< Constants::AREA_INFO << GetArea()
		<< Constants::PERIMETR_INFO << GetPerimeter()
		<< Constants::OUTLINECOLOR_INFO << std::hex << std::setfill('0') << std::setw(Constants::HALFBITES_COUNT) << (m_outlineColor & Constants::RGBMask)
		<< Constants::FILLCOLOR_INFO << std::hex << std::setfill('0') << std::setw(Constants::HALFBITES_COUNT) << (m_fillColor & Constants::RGBMask);
	return oss.str();
}

std::string CCircle::GetShapeType() const
{
	return Constants::TYPE_CIRCLE;
}

/*uint32_t CCircle::GetOutlineColor() const
{
	return outlineColor;
}*/

/*uint32_t CCircle::GetFillColor() const
{
	return fillColor;
}*/

CPoint CCircle::GetCenter() const
{
	return m_center;
}

double CCircle::GetRadius() const
{
	return m_radius;
}

float CCircle::GetOutlineThickness() const
{
	return m_outlineThickness;
}

sf::FloatRect CCircle::GetBoundingBox() const
{
	float left = m_center.x - m_radius;
	float top = m_center.y - m_radius;
	float width = 2 * m_radius;
	float height = 2 * m_radius;

	return sf::FloatRect(sf::Vector2(left, top), sf::Vector2(width, height));
}

bool CCircle::IsInside(const CPoint& point) const
{
	float dx = point.x - m_center.x;
	float dy = point.y - m_center.y;
	return (dx * dx + dy * dy) <= (m_radius * m_radius);
}

void CCircle::Move(float dx, float dy)
{
	m_center.x += dx;
	m_center.y += dy;
}

std::unique_ptr<IShapeAdapter> CCircle::CreateAdapter() const
{
	return std::make_unique<SFMLCircleAdapter>();
}

void CCircle::SetOutlineColor(uint32_t color)
{
	m_outlineColor = color;
}

void CCircle::SetFillColor(uint32_t color)
{
	m_fillColor = color;
}

void CCircle::SetOutlineThickness(float thickness)
{
	m_outlineThickness = thickness;
}

std::unique_ptr<IShape> CCircle::Clone() const
{
	return std::make_unique<CCircle>(*this);
}

void CCircle::Accept(IShapeVisitor& visitor)
{
	visitor.Visit(*this);
}
// Аналогично для CRectangle, CTriangle, CLineSegment
/*void CCircle::Draw(ICanvas& canvas) const {

	circle.setRadius(radius);

	double centerX = center.x - radius;
	double centerY = center.y - radius;
	circle.setPosition(sf::Vector2f(static_cast<float>(centerX), static_cast<float>(centerY)));

	sf::Color Fcolor((fillColor << 8) | 0x000000FF);
	sf::Color Ocolor((outlineColor << 8) | 0x000000FF);
	circle.setFillColor(Fcolor);
	circle.setOutlineThickness(1.f);
	circle.setOutlineColor(Ocolor);

	canvas.Draw(circle);
}*/

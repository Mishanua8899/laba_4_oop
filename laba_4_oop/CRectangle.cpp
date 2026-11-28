#include "CRectangle.h"
#include "Constants.h"
#include "SFMLRectangleAdapter.h"
#include <iomanip>
#include <sstream>

double roundToHundredths(double value);

CRectangle::CRectangle(CPoint leftTop, double width, double height, uint32_t outlineColor, uint32_t fillColor)
{
	this->m_leftTop = leftTop;
	this->m_width = width;
	this->m_height = height;

	this->m_outlineColor = outlineColor;
	this->m_fillColor = fillColor;
}

double CRectangle::GetArea() const
{
	double result = m_width * m_height;
	return roundToHundredths(result);
}

double CRectangle::GetPerimeter() const
{
	double result = 2 * (m_width + m_height);
	return roundToHundredths(result);
}

std::string CRectangle::ToString() const
{
	std::ostringstream oss;
	oss << Constants::TYPE_RECTANGLE << ":" << Constants::POINT_POS << "(" << m_leftTop.x << ", " << m_leftTop.y << ")"
		<< Constants::WIDTH_INFO << m_width
		<< Constants::HEIGHT_INFO << m_height
		<< Constants::AREA_INFO << GetArea()
		<< Constants::PERIMETR_INFO << GetPerimeter()
		<< Constants::OUTLINECOLOR_INFO << std::hex << std::setfill('0') << std::setw(Constants::HALFBITES_COUNT) << (m_outlineColor & Constants::RGBMask)
		<< Constants::FILLCOLOR_INFO << std::hex << std::setfill('0') << std::setw(Constants::HALFBITES_COUNT) << (m_fillColor & Constants::RGBMask);
	return oss.str();
}

std::string CRectangle::GetShapeType() const
{
	return Constants::TYPE_RECTANGLE;
}

/*uint32_t CRectangle::GetOutlineColor() const
{
	return outlineColor;
}

uint32_t CRectangle::GetFillColor() const
{
	return fillColor;
}*/

CPoint CRectangle::GetLeftTop() const
{
	return m_leftTop;
}

CPoint CRectangle::GetRightBottom() const
{
	return CPoint(m_leftTop.x + m_width, m_leftTop.y + m_height);
}

double CRectangle::GetWidth() const
{
	return m_width;
}

double CRectangle::GetHeight() const
{
	return m_height;
}


float CRectangle::GetOutlineThickness() const
{
	return m_outlineThickness;
}


bool CRectangle::IsInside(const CPoint& point) const
{
	bool isInsideX = (point.x >= GetLeftTop().x && point.x <= GetRightBottom().x);
	bool isInsideY = (point.y >= GetLeftTop().y && point.y <= GetRightBottom().y);

	return isInsideX && isInsideY;
}

sf::FloatRect CRectangle::GetBoundingBox() const
{
	float left = std::min(m_leftTop.x, GetRightBottom().x);
	float top = std::min(m_leftTop.y, GetRightBottom().y);
	float width = std::abs(GetRightBottom().x - m_leftTop.x);
	float height = std::abs(GetRightBottom().y - m_leftTop.y);

	return sf::FloatRect(sf::Vector2(left, top), sf::Vector2(width, height));
}

void CRectangle::Move(float dx, float dy)
{
	m_leftTop.x += dx;
	m_leftTop.y += dy;
}

std::unique_ptr<IShapeAdapter> CRectangle::CreateAdapter() const
{
	return std::make_unique<SFMLRectangleAdapter>();
}

void CRectangle::SetOutlineColor(uint32_t color)
{
	m_outlineColor = color;
}

void CRectangle::SetFillColor(uint32_t color)
{
	m_fillColor = color;
}

void CRectangle::SetOutlineThickness(float thickness)
{
	m_outlineThickness = thickness;
}

std::unique_ptr<IShape> CRectangle::Clone() const
{
	return std::make_unique<CRectangle>(*this);
}

void CRectangle::Accept(IShapeVisitor& visitor)
{
	visitor.Visit(*this);
}
/*void CRectangle::Draw(ICanvas& canvas) const {
	CPoint rightTop(leftTop.x + width, leftTop.y);
	CPoint rightBottom(leftTop.x + width, leftTop.y + height);
	CPoint leftBottom(leftTop.x, leftTop.y + height);
	std::vector<CPoint> points = { leftTop, rightTop, rightBottom, leftBottom };
	canvas.DrawPolygon(points, fillColor);
	canvas.DrawLine(leftTop, rightTop, outlineColor);
	canvas.DrawLine(rightTop, rightBottom, outlineColor);
	canvas.DrawLine(rightBottom, leftBottom, outlineColor);
	canvas.DrawLine(leftBottom, leftTop, outlineColor);

	rectangle.setSize({ static_cast<float>(width), static_cast<float>(height) });

	sf::Color Fcolor((fillColor << 8) | 0x000000FF);
	sf::Color Ocolor((outlineColor << 8) | 0x000000FF);
	rectangle.setFillColor(Fcolor);
	rectangle.setOutlineThickness(1.f);
	rectangle.setOutlineColor(Ocolor);

	rectangle.setPosition({ static_cast<float>(leftTop.x), static_cast<float>(leftTop.y) });

	canvas.Draw(rectangle);
}*/
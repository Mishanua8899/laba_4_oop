#include "CTriangle.h"
#include "Constants.h"
#include "SFML/Graphics.hpp"
#include "SFMLTriangleAdapter.h"
#include <cmath>
#include <iomanip>
#include <sstream>

double roundToHundredths(double value);

CTriangle::CTriangle(CPoint vertex1, CPoint vertex2, CPoint vertex3, uint32_t outlineColor, uint32_t fillColor)
{
	this->m_vertex1 = vertex1;
	this->m_vertex2 = vertex2;
	this->m_vertex3 = vertex3;

	this->m_outlineColor = outlineColor;
	this->m_fillColor = fillColor;
}

double CTriangle::GetArea() const
{
	double result = 0.5 * std::abs((m_vertex2.x - m_vertex1.x) * (m_vertex3.y - m_vertex1.y) - (m_vertex3.x - m_vertex1.x) * (m_vertex2.y - m_vertex1.y));
	return roundToHundredths(result);
}

double CTriangle::GetPerimeter() const
{
	double side1 = std::pow(std::pow((m_vertex2.x - m_vertex1.x), 2) + std::pow((m_vertex2.y - m_vertex1.y), 2), 0.5);
	double side2 = std::pow(std::pow((m_vertex3.x - m_vertex2.x), 2) + std::pow((m_vertex3.y - m_vertex2.y), 2), 0.5);
	double side3 = std::pow(std::pow((m_vertex3.x - m_vertex1.x), 2) + std::pow((m_vertex3.y - m_vertex1.y), 2), 0.5);

	return roundToHundredths(side1 + side2 + side3);
}

/*uint32_t CTriangle::GetOutlineColor() const
{
	return outlineColor;
}

uint32_t CTriangle::GetFillColor() const
{
	return fillColor;
}*/

CPoint CTriangle::GetVertex1() const
{
	return m_vertex1;
}

CPoint CTriangle::GetVertex2() const
{
	return m_vertex2;
}

CPoint CTriangle::GetVertex3() const
{
	return m_vertex3;
}


float CTriangle::GetOutlineThickness() const
{
	return m_outlineThickness;
}

std::string CTriangle::ToString() const
{
	std::ostringstream oss;
	oss << Constants::TYPE_TRIANGLE << ": " << Constants::VERTICES << " ("
		<< m_vertex1.x << ", " << m_vertex1.y << "), ("
		<< m_vertex2.x << ", " << m_vertex2.y << "), ("
		<< m_vertex3.x << ", " << m_vertex3.y << ")"
		<< Constants::AREA_INFO << GetArea()
		<< Constants::PERIMETR_INFO << GetPerimeter()
		<< Constants::OUTLINECOLOR_INFO << std::hex << std::setfill('0') << std::setw(Constants::HALFBITES_COUNT) << (m_outlineColor & Constants::RGBMask)
		<< Constants::FILLCOLOR_INFO << std::hex << std::setfill('0') << std::setw(Constants::HALFBITES_COUNT) << (m_fillColor & Constants::RGBMask);
	return oss.str();
}

std::string CTriangle::GetShapeType() const
{
	return Constants::TYPE_TRIANGLE;
}

bool CTriangle::IsInside(const CPoint& point) const
{

	auto sign = [](CPoint p1, CPoint p2, CPoint p3) {
		return (p1.x - p3.x) * (p2.y - p3.y) - (p2.x - p3.x) * (p1.y - p3.y);
	};

	float d1 = sign(point, m_vertex1, m_vertex2);
	float d2 = sign(point, m_vertex2, m_vertex3);
	float d3 = sign(point, m_vertex3, m_vertex1);

	bool hasNeg = (d1 < 0) || (d2 < 0) || (d3 < 0);
	bool hasPos = (d1 > 0) || (d2 > 0) || (d3 > 0);

	return !(hasNeg && hasPos);
}

sf::FloatRect CTriangle::GetBoundingBox() const
{
	float minX = std::min({ m_vertex1.x, m_vertex2.x, m_vertex3.x });
	float minY = std::min({ m_vertex1.y, m_vertex2.y, m_vertex3.y });
	float maxX = std::max({ m_vertex1.x, m_vertex2.x, m_vertex3.x });
	float maxY = std::max({ m_vertex1.y, m_vertex2.y, m_vertex3.y });
	return sf::FloatRect(sf::Vector2<float>(minX, minY), sf::Vector2<float>(maxX - minX, maxY - minY));
}

void CTriangle::Move(float dx, float dy)
{
	m_vertex1.x += dx;
	m_vertex1.y += dy;
	m_vertex2.x += dx;
	m_vertex2.y += dy;
	m_vertex3.x += dx;
	m_vertex3.y += dy;
}

std::unique_ptr<IShapeAdapter> CTriangle::CreateAdapter() const
{
	return std::make_unique<SFMLTriangleAdapter>();
}

void CTriangle::SetOutlineColor(uint32_t color)
{
	m_outlineColor = color;
}

void CTriangle::SetFillColor(uint32_t color)
{
	m_fillColor = color;
}

void CTriangle::SetOutlineThickness(float thickness)
{
	m_outlineThickness = thickness;
}

std::unique_ptr<IShape> CTriangle::Clone() const
{
	return std::make_unique<CTriangle>(*this);
}

void CTriangle::Accept(IShapeVisitor& visitor)
{
	visitor.Visit(*this);
}
/*void CTriangle::Draw(ICanvas& canvas) const {
	std::vector<CPoint> points = {vertex1, vertex2, vertex3};
	canvas.DrawPolygon(points, fillColor);
	canvas.DrawLine(vertex1, vertex2, outlineColor);
	canvas.DrawLine(vertex2, vertex3, outlineColor);
	canvas.DrawLine(vertex3, vertex1, outlineColor);


	std::vector<CPoint> vertexes{ vertex1, vertex2, vertex3 };
	sf::ConvexShape polygon;
	polygon.setPointCount(3);
	for (size_t i = 0; i < vertexes.size(); ++i)
	{
		polygon.setPoint(i, sf::Vector2f(static_cast<float>(vertexes[i].x), static_cast<float>(vertexes[i].y)));
	}

	sf::Color Fcolor((fillColor << 8) | 0x000000FF);
	sf::Color Ocolor((outlineColor << 8) | 0x000000FF);
	polygon.setFillColor(Fcolor);
	polygon.setOutlineThickness(1.f);
	polygon.setOutlineColor(Ocolor);

	canvas.Draw(polygon);
}*/

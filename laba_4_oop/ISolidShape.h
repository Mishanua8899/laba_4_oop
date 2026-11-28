#pragma once
#include "IShape.h"
class ISolidShape : public IShape
{
public:
	virtual ~ISolidShape() = default;
	virtual uint32_t GetFillColor() const { return m_fillColor; };
	void SetFillColor(uint32_t color) override { m_fillColor = color; };

protected:
	uint32_t m_fillColor;
};

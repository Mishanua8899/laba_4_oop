#include "ShapeBuilder.h"
#include "CCircle.h"
#include "CRectangle.h"
#include "CTriangle.h"
#include "CLineSegment.h"
#include "CompositeShape.h"
#include "Constants.h"
#include <iomanip>

std::unique_ptr<IShape> ShapeBuilder::Build(const std::string& type, std::istream& in) const
{
	double x, y, a, b, c, d;
	uint32_t outline, fill;

	if (type == Constants::TYPE_CIRCLE)
	{
		in >> x >> y >> a;
		in >> std::hex >> outline >> fill >> std::dec;
		return std::make_unique<CCircle>(CPoint{ x, y }, a, outline, fill);
	}
	else if (type == Constants::TYPE_RECTANGLE)
	{
		in >> x >> y >> a >> b;
		in >> std::hex >> outline >> fill >> std::dec;
		return std::make_unique<CRectangle>(CPoint{ x, y }, a, b, outline, fill);
	}
	else if (type == Constants::TYPE_TRIANGLE)
	{
		in >> x >> y >> a >> b >> c >> d;
		in >> std::hex >> outline >> fill >> std::dec;
		return std::make_unique<CTriangle>(CPoint{ x, y }, CPoint{ a, b }, CPoint{ c, d }, outline, fill);
	}
	else if (type == Constants::TYPE_LINE)
	{
		in >> x >> y >> a >> b;
		in >> std::hex >> outline >> std::dec;
		return std::make_unique<CLineSegment>(CPoint{ x, y }, CPoint{ a, b }, outline);
	}
	else if (type == Constants::TYPE_COMPOSITE)
	{
		size_t count;
		in >> count;
		if (!in || count > Constants::MAX_SHAPES_IN_FILE)
			throw std::runtime_error(Constants::ERROR_INVALID_NESTED_SHAPES_COUNT);
		auto group = std::make_unique<CompositeShape>();
		for (size_t i = 0; i < count; ++i)
		{
			std::string childType;
			in >> childType;
			if (!in)
			{
				throw std::runtime_error(Constants::ERROR_CORRUPTED_SHAPES_FILE);
			}
			group->AddChild(Build(childType, in));
		}
		return group;
	}
	throw std::runtime_error(Constants::ERROR_UNKNOWN_SHAPE_TYPE + type);
}
#include "SecondaryStrategyFunctions.h"

void WriteColor(std::ostream& out, std::uint32_t color)
{
	const auto flags = out.flags();
	const auto fill = out.fill();

	out << std::hex << std::setw(6) << std::setfill('0')
		<< (color & 0xFFFFFFu);

	out.flags(flags);
	out.fill(fill);
}

void WriteColor(std::ostream& out, const std::string& color)
{
	out << color;
}

void WriteShape(std::ostream& out, const IShape& shape)
{
	out << std::setprecision(17);

	if (const auto* c = dynamic_cast<const CCircle*>(&shape))
	{
		const auto p = c->GetCenter();
		out << Constants::TYPE_CIRCLE << ' '
			<< p.x << ' ' << p.y << ' '
			<< c->GetRadius() << ' ';
		WriteColor(out, c->GetOutlineColor());
		out << ' ';
		WriteColor(out, c->GetFillColor());
		out << '\n';
	}
	else if (const auto* r = dynamic_cast<const CRectangle*>(&shape))
	{
		const auto p = r->GetLeftTop();
		out << Constants::TYPE_RECTANGLE << ' '
			<< p.x << ' ' << p.y << ' '
			<< r->GetWidth() << ' ' << r->GetHeight() << ' ';
		WriteColor(out, r->GetOutlineColor());
		out << ' ';
		WriteColor(out, r->GetFillColor());
		out << '\n';
	}
	else if (const auto* t = dynamic_cast<const CTriangle*>(&shape))
	{
		const auto a = t->GetVertex1();
		const auto b = t->GetVertex2();
		const auto c = t->GetVertex3();

		out << Constants::TYPE_TRIANGLE << ' '
			<< a.x << ' ' << a.y << ' '
			<< b.x << ' ' << b.y << ' '
			<< c.x << ' ' << c.y << ' ';
		WriteColor(out, t->GetOutlineColor());
		out << ' ';
		WriteColor(out, t->GetFillColor());
		out << '\n';
	}
	else if (const auto* l = dynamic_cast<const CLineSegment*>(&shape))
	{
		const auto a = l->GetStartPoint();
		const auto b = l->GetEndPoint();

		out << Constants::TYPE_LINE << ' '
			<< a.x << ' ' << a.y << ' '
			<< b.x << ' ' << b.y << ' ';
		WriteColor(out, l->GetOutlineColor());
		out << '\n';
	}
	else if (const auto* composite = dynamic_cast<const CompositeShape*>(&shape))
	{
		out << Constants::TYPE_COMPOSITE << ' '
			<< composite->GetChildren().size() << '\n';

		for (const auto& child : composite->GetChildren())
			WriteShape(out, *child);
	}
	else
	{
		throw std::runtime_error(Constants::ERROR_UNKNOWN_SHAPE_TYPE_ON_SAVE);
	}
}
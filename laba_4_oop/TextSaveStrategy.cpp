#include "TextSaveStrategy.h"
#include "SecondaryStrategyFunctions.h"

void TextSaveStrategy::Save(const CompositeDrawing& drawing, const std::string& path) const
{
	std::ofstream out(path, std::ios::trunc);
	if (!out)
	{
		throw std::runtime_error(Constants::ERROR_OPEN_FILE_FOR_WRITE + path);
	}
	out << Constants::MAGIC << '\n' << drawing.GetCountShapes() << '\n';
	for (size_t i = 0; i < drawing.GetCountShapes(); ++i)
	{
		WriteShape(out, *drawing.GetShape(i));
	}
	if (!out)
	{
		throw std::runtime_error(Constants::ERROR_TEXT_WRITE);
	}
}
#include "BinarySaveStrategy.h"
#include "SecondaryStrategyFunctions.h"

void BinarySaveStrategy::Save(const CompositeDrawing& drawing, const std::string& path) const
{
	std::ostringstream payload;
	payload << drawing.GetCountShapes() << '\n';
	for (size_t i = 0; i < drawing.GetCountShapes(); ++i)
	{
		WriteShape(payload, *drawing.GetShape(i));
	}
	const std::string bytes = payload.str();
	std::ofstream out(path, std::ios::binary | std::ios::trunc);
	if (!out)
	{
		throw std::runtime_error(Constants::ERROR_OPEN_FILE_FOR_WRITE + path);
	}
	const uint32_t version = 1;
	const uint64_t size = bytes.size();
	out.write(Constants::MAGIC, sizeof(Constants::MAGIC) - 1);
	out.write(reinterpret_cast<const char*>(&version), sizeof(version));
	out.write(reinterpret_cast<const char*>(&size), sizeof(size));
	out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
	if (!out)
	{
		throw std::runtime_error(Constants::ERROR_BINARY_WRITE);
	}
}
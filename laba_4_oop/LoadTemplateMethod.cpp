#include "LoadTemplateMethod.h"
#include "Constants.h"

std::vector<std::unique_ptr<IShape>> LoadTemplateMethod::Load(const std::string& path) const
{
	std::string payload = ReadPayload(path);
	std::istringstream input(payload);
	size_t count = 0;
	input >> count;
	if (!input || count > Constants::MAX_SHAPES_IN_FILE)
	{
		throw std::runtime_error(Constants::ERROR_INVALID_SHAPES_COUNT);
	}
	std::vector<std::unique_ptr<IShape>> shapes;
	shapes.reserve(count);
	for (size_t i = 0; i < count; ++i)
	{
		ReadShape(input, shapes);
	}

	if (!input && count != 0)
	{
		throw std::runtime_error(Constants::ERROR_INCOMPLETE_FILE);
	}
	return shapes;
}

void LoadTemplateMethod::ReadShape(std::istream& input, std::vector<std::unique_ptr<IShape>>& result) const
{
	std::string type;
	input >> type;
	if (!input)
	{
		throw std::runtime_error(Constants::ERROR_UNEXPECTED_END_OF_FILE);
	}
	result.push_back(m_builder.Build(type, input));
	if (!input)
	{
		throw std::runtime_error(Constants::ERROR_RESTORE_SHAPE_PARAMS);
	}
}
#include "TextLoadTemplateMethod.h"
#include "Constants.h"

std::string TextLoadTemplateMethod::ReadPayload(const std::string& path) const
{
	std::ifstream in(path);
	if (!in)
		throw std::runtime_error(Constants::ERROR_OPEN_FILE + path);
	std::string magic;
	std::getline(in, magic);
	if (magic != Constants::MAGIC)
		throw std::runtime_error(Constants::ERROR_TEXT_INVALID_FORMAT);
	return std::string(std::istreambuf_iterator<char>(in), {});
}
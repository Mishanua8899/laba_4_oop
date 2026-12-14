#include "BinaryLoadTemplateMethod.h"
#include "Constants.h"

std::string BinaryLoadTemplateMethod::ReadPayload(const std::string& path) const
{
	std::ifstream in(path, std::ios::binary);
	if (!in)
		throw std::runtime_error(Constants::ERROR_OPEN_FILE + path);
	char magic[sizeof(Constants::MAGIC) - 1];
	uint32_t version = 0;
	uint64_t size = 0;
	in.read(magic, sizeof(magic));
	in.read(reinterpret_cast<char*>(&version), sizeof(version));
	in.read(reinterpret_cast<char*>(&size), sizeof(size));
	if (!in || std::string(magic, sizeof(magic)) != Constants::MAGIC || version != 1 || size > 100000000)
	{
		throw std::runtime_error(Constants::ERROR_BINARY_INVALID);
	}
	std::string payload(static_cast<size_t>(size), '\0');
	in.read(payload.data(), static_cast<std::streamsize>(size));
	if (!in)
		throw std::runtime_error(Constants::ERROR_BINARY_TRUNCATED);
	return payload;
}
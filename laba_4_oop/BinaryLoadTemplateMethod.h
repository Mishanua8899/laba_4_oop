#pragma once
#include <fstream>
#include "LoadTemplateMethod.h"
class BinaryLoadTemplateMethod final : public LoadTemplateMethod
{
protected:
	std::string ReadPayload(const std::string& path) const override;
};
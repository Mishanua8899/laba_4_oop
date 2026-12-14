#pragma once
#include <string>
#include <fstream>
#include "LoadTemplateMethod.h"
class TextLoadTemplateMethod final : public LoadTemplateMethod
{
protected:
	std::string ReadPayload(const std::string& path) const override;
};
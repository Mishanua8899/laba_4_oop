#pragma once
#include "IShape.h"
#include <memory>
#include <istream>
#include <string>

class ShapeBuilder {
public:
    std::unique_ptr<IShape> Build(const std::string& type, std::istream& data) const;
};
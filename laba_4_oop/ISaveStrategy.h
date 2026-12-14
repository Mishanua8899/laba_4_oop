#pragma once
#include "Drawing.h"
#include <string>
class IShapeSaveStrategy {
public:
    virtual ~IShapeSaveStrategy() = default;
    virtual void Save(const CompositeDrawing& drawing, const std::string& path) const = 0;
};
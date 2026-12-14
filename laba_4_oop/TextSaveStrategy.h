#pragma once
#include "ISaveStrategy.h"
#include "CCircle.h"
#include "CLineSegment.h"
#include "CRectangle.h"
#include "CTriangle.h"
#include "Constants.h"
#include "CompositeShape.h"
#include "Constants.h"
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
class TextSaveStrategy : public IShapeSaveStrategy
{
public:
	void Save(const CompositeDrawing& drawing, const std::string& path) const override;
};
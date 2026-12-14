#pragma once
#include "IShape.h"
#include "CCircle.h"
#include "CLineSegment.h"
#include "CRectangle.h"
#include "CTriangle.h"
#include "Constants.h"
#include "CompositeShape.h"
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
void WriteShape(std::ostream& out, const IShape& shape);
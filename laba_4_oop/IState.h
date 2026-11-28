#pragma once
#include "CPoint.h"

class IState {
public:
    virtual ~IState() = default;
    virtual void OnMouseDown(const CPoint& pos, bool isShift) = 0;
    virtual void OnMouseMove(const CPoint& pos) = 0;
    virtual void OnMouseUp() = 0;
};
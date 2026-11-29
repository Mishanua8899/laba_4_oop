#pragma once
#include "Drawing.h"
#include "CompositeShape.h"
#include <vector>
#include <set>
#include <SFML/Window.hpp>

class SelectionManager {
public:
    SelectionManager(CompositeDrawing& drawing) : m_drawing(drawing) {}

    void HandleMouseClick(const CPoint& clickPos, bool isShiftPressed);
    void HandleMouseMove(const CPoint& currentPos);
    void HandleMouseRelease();

    void GroupSelected();
    void UngroupSelected();

    void SetCanvasBounds(const sf::FloatRect& bounds);

    bool IsDragging() { return m_isDragging; };
    void SetUngrouped(bool value);
    const std::set<IShape*>& GetSelectedShapes();
    sf::FloatRect GetSelectionBounds();
    std::vector<sf::FloatRect> GetSelectionBoxes();
    void ClearSelectedShapes();
private:
    IShape* FindShapeAt(const CPoint& point);
    void StartDrag(const CPoint& pos);

    CompositeDrawing& m_drawing;
    std::set<IShape*> m_selectedShapes;
    bool m_isDragging = false;
    CPoint m_lastMousePos = { 0, 0 };

    sf::FloatRect m_canvasBounds; 
    bool m_hasCanvasBounds = false;

    bool m_ungrouped = false;
};

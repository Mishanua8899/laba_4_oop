#pragma once
#include "Drawing.h"
#include "Memento.h"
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


    std::set<size_t> GetSelectedIndices() const;
    void SetSelectedIndices(const std::set<size_t>& indices);

    SelectionSnapshot GetSelectionSnapshot() const;
    void ApplySelectionSnapshot(const SelectionSnapshot& snapshot);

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

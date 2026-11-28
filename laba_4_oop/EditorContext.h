#pragma once
#include "HistoryManager.h"
#include <memory>
#include <cstdint>

class IState;
class SelectionManager;
class CompositeDrawing;
class CPoint; 

enum class ToolMode {
    DragAndDrop,
    Fill
};

class EditorContext {

public:
    EditorContext(SelectionManager& selMgr, CompositeDrawing& drawing);
    ~EditorContext();

    void SetMode(ToolMode mode);

    uint32_t GetCurrentFillColor() const;
    void SetCurrentFillColor(uint32_t color);
    uint32_t GetCurrentOutlineColor() const;
    void SetCurrentOutlineColor(uint32_t color);
    float GetCurrentThickness() const;
    void SetCurrentThickness(float thickness);

    void HandleMouseDown(const CPoint& pos, bool isShift);
    void HandleMouseMove(const CPoint& pos);
    void HandleMouseUp();

    SelectionManager& GetSelectionManager();
    CompositeDrawing& GetDrawing();

    void SetDraggingHistorySaved(bool saved) { m_isDraggingHistorySaved = saved; }
    bool IsDraggingHistorySaved() const { return m_isDraggingHistorySaved; }

    HistoryManager& GetHistory() { return m_history; };
private:
    std::unique_ptr<IState> m_currentState;

    SelectionManager& m_selMgr;
    CompositeDrawing& m_drawing;
    HistoryManager m_history;

    uint32_t m_currentFillColor;
    uint32_t m_currentOutlineColor;
    float m_currentThickness;

    bool m_isDraggingHistorySaved = false;
};
#pragma once
#include <memory>
#include "ShapeController.h"
#include "Drawing.h"
#include "SFMLWindowHandler.h"
#include "EditorContext.h"
#include "Toolbar.h"
#include "SelectionManager.h"

class Application {
public:
    static Application& GetInstance();

    bool Initialize(int argc, char* argv[]);
    void Run();

    CompositeDrawing& GetDrawing();
    SFMLWindowHandler& GetWindowHandler();
    EditorContext& GetEditorContext();
    Toolbar& GetToolbar();

private:
    Application() = default;
    ~Application() = default;
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    std::unique_ptr<ShapeController> m_controller;
    std::unique_ptr<CompositeDrawing> m_drawing;
    std::unique_ptr<SelectionManager> m_selectionMgr; 
    std::unique_ptr<EditorContext> m_editorContext;   
    std::unique_ptr<Toolbar> m_toolbar;               

    std::unique_ptr<SFMLWindowHandler> m_windowHandler;
};
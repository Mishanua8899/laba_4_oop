#pragma once
#include <SFML/Graphics.hpp>
#include "Drawing.h"
#include "DrawingRenderer.h"
#include "EditorContext.h"
#include "Toolbar.h"

class SFMLWindowHandler {
public:
    SFMLWindowHandler(int width, int height, const std::string& title);

    void Run(CompositeDrawing& drawing, EditorContext& context, Toolbar& toolbar);

private:
    sf::RenderWindow m_window;
    DrawingRenderer m_renderer;

    void ProcessEvents(EditorContext& context, Toolbar& toolbar);
    void Render(CompositeDrawing& drawing, EditorContext& context, Toolbar& toolbar);
};
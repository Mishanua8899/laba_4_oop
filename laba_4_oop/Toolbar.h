#pragma once

#include "Button.h"
#include "EditorContext.h"
#include "AddShapeCommand.h"
#include <vector>
#include <memory>

class EditorContext;

class Toolbar {
private:
    std::vector<std::unique_ptr<Button>> m_buttons;
    sf::Font m_font;
    std::vector<sf::Text> m_labels;
public:
    void Initialize(EditorContext& context);

    void Update(const sf::RenderWindow& window);
    void Render(sf::RenderTarget& target);

    void AddRowLabel(const std::string& text, float rowY);

    void CreateToolButton(EditorContext& context, float x, float y, ToolMode mode, const std::string& texturePath);
    void CreateShapeButton(EditorContext& context, float x, float y, ShapeType type, const std::string& texturePath);

    void CreateFillButton(EditorContext& context, float x, float y, uint32_t color, const sf::Color& sfColor);
    void CreateOutlineButton(EditorContext& context, float x, float y, uint32_t color, const sf::Color& sfColor);
    void CreateThicknessButton(EditorContext& context, float x, float y, float thickness);
};
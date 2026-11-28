#include "Toolbar.h"
#include "AddShapeCommand.h" 
#include "UndoableCommand.h"
#include "SetFillColorCommand.h"
#include <iostream>
#include "SetOutlineColorCommand.h"
#include "SetThicknessCommand.h"
#include "SetToolModeCommand.h"
#include "EditorContext.h"
#include "Constants.h"

void Toolbar::Initialize(EditorContext& context)
{
    if (!m_font.openFromFile(Constants::FONT_PATH))
    {
        std::cerr << "Íå óäàëîñü çàãðóçèòü øðèôò ïî ïóòè: " << Constants::FONT_PATH << std::endl;
    }

    // 1. States
    AddRowLabel("States", Constants::ROW_1_Y);
    float y1 = Constants::ROW_1_Y + Constants::BUTTON_Y_OFFSET;
    CreateToolButton(context, Constants::POS_X_1, y1, ToolMode::DragAndDrop, Constants::DRAG_DROP_TEXTURE_PATH);
    CreateToolButton(context, Constants::POS_X_2, y1, ToolMode::Fill, Constants::FILL_TEXTURE_PATH);

    // 2. Create shape
    AddRowLabel("Create shape", Constants::ROW_2_Y);
    float y2 = Constants::ROW_2_Y + Constants::BUTTON_Y_OFFSET;
    CreateShapeButton(context, Constants::POS_X_1, y2, ShapeType::Circle, Constants::DRAW_CIRCLE_TEXTURE_PATH);
    CreateShapeButton(context, Constants::POS_X_2, y2, ShapeType::Rectangle, Constants::DRAW_RECTANGLE_TEXTURE_PATH);
    CreateShapeButton(context, Constants::POS_X_3, y2, ShapeType::Line, Constants::DRAW_LINE_TEXTURE_PATH);
    CreateShapeButton(context, Constants::POS_X_4, y2, ShapeType::Triangle, Constants::DRAW_TRIANGLE_TEXTURE_PATH);

    // 3. Fill Color
    AddRowLabel("Fill Color", Constants::ROW_3_Y);
    float y3 = Constants::ROW_3_Y + Constants::BUTTON_Y_OFFSET;
    CreateFillButton(context, Constants::POS_X_1, y3, Constants::RED_WITH_ALPHA_SHIFT, sf::Color::Red);
    CreateFillButton(context, Constants::POS_X_2, y3, Constants::GREEN_WITH_ALPHA_SHIFT, sf::Color::Green);
    CreateFillButton(context, Constants::POS_X_3, y3, Constants::BLUE_WITH_ALPHA_SHIFT, sf::Color::Blue);

    // 4. Outline color
    AddRowLabel("Outline color", Constants::ROW_4_Y);
    float y4 = Constants::ROW_4_Y + Constants::BUTTON_Y_OFFSET;
    CreateOutlineButton(context, Constants::POS_X_1, y4, Constants::RED_WITH_ALPHA_SHIFT, sf::Color::Red);
    CreateOutlineButton(context, Constants::POS_X_2, y4, Constants::GREEN_WITH_ALPHA_SHIFT, sf::Color::Green);
    CreateOutlineButton(context, Constants::POS_X_3, y4, Constants::BLUE_WITH_ALPHA_SHIFT, sf::Color::Blue);

    // 5. Outline thickness
    AddRowLabel("Outline thickness", Constants::ROW_5_Y);
    float y5 = Constants::ROW_5_Y + Constants::BUTTON_Y_OFFSET;
    CreateThicknessButton(context, Constants::POS_X_1, y5, 1.0f);
    CreateThicknessButton(context, Constants::POS_X_2, y5, 2.0f);
    CreateThicknessButton(context, Constants::POS_X_3, y5, 3.0f);
}

// ================= ÐÅÀËÈÇÀÖÈß ÏÐÈÂÀÒÍÛÕ ÌÅÒÎÄÎÂ =================

void Toolbar::AddRowLabel(const std::string& text, float rowY)
{
    sf::Text label(m_font);
    label.setString(text);
    label.setCharacterSize(Constants::FONT_SIZE);
    label.setFillColor(sf::Color::Black);
    label.setPosition({ Constants::TEXT_START_POS_X, rowY });
    m_labels.push_back(std::move(label));
}

void Toolbar::CreateToolButton(EditorContext& context, float x, float y, ToolMode mode, const std::string& texturePath)
{
    auto texture = std::make_shared<sf::Texture>();
    texture->loadFromFile(texturePath);

    auto btn = std::make_unique<Button>(sf::Vector2f(x, y), sf::Vector2f(Constants::BUTTON_SIZE, Constants::BUTTON_SIZE), sf::Color::White);
    btn->SetTexture(texture);
    btn->SetCommand(std::make_unique<SetToolModeCommand>(context, mode));
    m_buttons.push_back(std::move(btn));
}

void Toolbar::CreateShapeButton(EditorContext& context, float x, float y, ShapeType type, const std::string& texturePath)
{
    auto texture = std::make_shared<sf::Texture>();
    texture->loadFromFile(texturePath);

    auto btn = std::make_unique<Button>(sf::Vector2f(x, y), sf::Vector2f(Constants::BUTTON_SIZE, Constants::BUTTON_SIZE), sf::Color::White);
    btn->SetTexture(texture);

    auto originalCommand = std::make_unique<AddShapeCommand>(context, type);
    btn->SetCommand(std::make_unique<UndoableCommand>(std::move(originalCommand), context));

    m_buttons.push_back(std::move(btn));
}

void Toolbar::CreateFillButton(EditorContext& context, float x, float y, uint32_t color, const sf::Color& sfColor)
{
    auto btn = std::make_unique<Button>(sf::Vector2f(x, y), sf::Vector2f(Constants::BUTTON_SIZE, Constants::BUTTON_SIZE), sfColor);
    btn->SetCommand(std::make_unique<SetFillColorCommand>(context, color));
    m_buttons.push_back(std::move(btn));
}

void Toolbar::CreateOutlineButton(EditorContext& context, float x, float y, uint32_t color, const sf::Color& sfColor)
{
    auto btn = std::make_unique<Button>(sf::Vector2f(x, y), sf::Vector2f(Constants::BUTTON_SIZE, Constants::BUTTON_SIZE), sfColor);
    btn->SetCommand(std::make_unique<SetOutlineColorCommand>(context, color));
    m_buttons.push_back(std::move(btn));
}

void Toolbar::CreateThicknessButton(EditorContext& context, float x, float y, float thickness)
{
    auto btn = std::make_unique<Button>(sf::Vector2f(x, y), sf::Vector2f(Constants::BUTTON_SIZE, Constants::BUTTON_SIZE), sf::Color(100, 100, 100));
    btn->SetCommand(std::make_unique<SetThicknessCommand>(context, thickness));
    m_buttons.push_back(std::move(btn));
}

void Toolbar::Update(const sf::RenderWindow& window)
{
    for (auto& btn : m_buttons)
    {
        btn->Update(window);
    }
}

void Toolbar::Render(sf::RenderTarget& target)
{
    for (auto& btn : m_buttons)
    {
        btn->Render(target);
    }
    for (const auto& label : m_labels)
    {
        target.draw(label);
    }
}
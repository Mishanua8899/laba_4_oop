#pragma once
#include "SFML/Graphics.hpp"
#include "ICommand.h"
#include <memory>

enum class ButtonVisualState {
    Idle,
    Hover,
    Pressed
};

class Button
{
private:
    sf::RectangleShape m_shape;
    std::unique_ptr<sf::Sprite> m_sprite;
    std::shared_ptr<sf::Texture> m_texture;

    sf::Color m_color;
    std::unique_ptr<ICommand> m_command;
    ButtonVisualState m_visualState;
    bool m_isClicked;

public:
    Button(sf::Vector2f position, sf::Vector2f size, sf::Color color);
    ~Button() = default;

    void SetCommand(std::unique_ptr<ICommand> command);
    void SetTexture(std::shared_ptr<sf::Texture> texture);

    void Update(const sf::RenderWindow& window);
    void Render(sf::RenderTarget& target);
};
#include "Button.h"

Button::Button(sf::Vector2f position, sf::Vector2f size, sf::Color color)
    : m_color(color),
    m_visualState(ButtonVisualState::Idle),
    m_isClicked(false) 
{
    m_shape.setPosition(position);
    m_shape.setSize(size);
    m_shape.setFillColor(m_color);
}

void Button::SetTexture(std::shared_ptr<sf::Texture> texture)
{
    m_texture = texture;
    if (m_texture) {
        m_sprite = std::make_unique<sf::Sprite>(*m_texture);
        m_sprite->setPosition(m_shape.getPosition()); 

        sf::Vector2u texSize = m_texture->getSize();
        sf::Vector2f shapeSize = m_shape.getSize();
        if (texSize.x > 0 && texSize.y > 0) {
            m_sprite->setScale(sf::Vector2f(shapeSize.x / texSize.x, shapeSize.y / texSize.y));
        }
    }
}

void Button::Update(const sf::RenderWindow& window) {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    bool isHover = m_shape.getGlobalBounds().contains({ static_cast<float>(mousePos.x), static_cast<float>(mousePos.y) });
    bool isPressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);

    if (isHover) {
        if (isPressed) {
            m_visualState = ButtonVisualState::Pressed;
            if (!m_isClicked) {
                m_isClicked = true;
                if (m_command) m_command->Execute();
            }
        }
        else {
            m_visualState = ButtonVisualState::Hover;
            m_isClicked = false;
        }
    }
    else {
        m_visualState = ButtonVisualState::Idle;
        m_isClicked = false;
    }
}

void Button::Render(sf::RenderTarget& target) {
    if (m_texture && m_sprite) {
        target.draw(*m_sprite);
    }
    else {
        target.draw(m_shape);
    }
}

void Button::SetCommand(std::unique_ptr<ICommand> command)
{
    m_command = std::move(command);
}
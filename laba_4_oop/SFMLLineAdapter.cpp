#include "SFMLLineAdapter.h"
#include "CLineSegment.h"
#include "Constants.h"

#include <SFML/System/Angle.hpp>
#include <cmath>


void SFMLLineAdapter::SyncWith(const IShape& shape)
{
    const auto* line = dynamic_cast<const CLineSegment*>(&shape);
    if (!line)
        return;

    const auto start = line->GetStartPoint();
    const auto end = line->GetEndPoint();

    const float dx = static_cast<float>(end.x - start.x);
    const float dy = static_cast<float>(end.y - start.y);
    const float length = std::sqrt(dx * dx + dy * dy);

    if (length < 0.0001f)
    {
        this->shape.setSize(sf::Vector2f(0.f, 0.f));
        return;
    }

    const float thickness = static_cast<float>(line->GetOutlineThickness());
    const float angleDeg = std::atan2(dy, dx) * Constants::RAD_TO_DEG;

    const sf::Color outlineColor((line->GetOutlineColor() << Constants::ALPHA_SHIFT) | Constants::ALPHA_SHIFT_MASK);

    this->shape.setSize(sf::Vector2f(length, thickness));
    this->shape.setOrigin({ 0.f, thickness / 2.f });
    this->shape.setPosition(sf::Vector2f(static_cast<float>(start.x), static_cast<float>(start.y)));

    this->shape.setRotation(sf::degrees(angleDeg));
    this->shape.setFillColor(outlineColor);
}

const sf::Drawable& SFMLLineAdapter::GetSFMLShape() const
{
    return this->shape;
}
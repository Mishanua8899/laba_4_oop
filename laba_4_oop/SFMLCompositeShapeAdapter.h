#pragma once
#include "SFML/Graphics.hpp"
#include "IShapeAdapter.h"
#include <vector>
#include <memory>

class SFMLCompositeShapeAdapter : public IShapeAdapter, public sf::Drawable {
public:
    void SyncWith(const IShape& shape) override;
    const sf::Drawable& GetSFMLShape() const override {return *this;}

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    std::vector<std::unique_ptr<IShapeAdapter>> m_childAdapters;
};
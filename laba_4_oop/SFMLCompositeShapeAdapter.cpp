#include "SFMLCompositeShapeAdapter.h"
#include "CompositeShape.h"
#include <stdexcept>

void SFMLCompositeShapeAdapter::SyncWith(const IShape& shape)
{
    const auto& composite = dynamic_cast<const CompositeShape&>(shape);

    m_childAdapters.clear();
    m_childAdapters.reserve(composite.GetChildren().size());

    for (const auto& child : composite.GetChildren())
    {
        if (child)
        {
            auto childAdapter = child->CreateAdapter();
            if (childAdapter)
            {
                childAdapter->SyncWith(*child); 
                m_childAdapters.push_back(std::move(childAdapter));
            }
        }
    }
}

void SFMLCompositeShapeAdapter::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    for (const auto& adapter : m_childAdapters)
    {
        target.draw(adapter->GetSFMLShape(), states);
    }
}
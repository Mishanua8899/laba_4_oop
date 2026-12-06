#pragma once
#include "IShape.h"
#include "Memento.h"
#include <stdexcept> 
#include <memory>
#include <set>
#include <vector>



class CompositeDrawing
{
public:
    CompositeDrawing(std::vector<std::unique_ptr<IShape>> shapes);
    ~CompositeDrawing() = default;
    void PushShape(std::unique_ptr<IShape> shape);
    size_t GetCountShapes() const noexcept;
    const IShape* GetShape(size_t index) const;
    IShape* GetShape(size_t index);
    std::unique_ptr<IShape> ExtractShape(const IShape* shapePtr);

    std::unique_ptr<Memento> Save(const std::set<size_t>& selectedIndices) const;
    void Restore(const Memento& memento);

private:
    std::vector<std::unique_ptr<IShape>> m_shapes;
};

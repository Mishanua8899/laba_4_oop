#pragma once
#include <vector>
#include <memory>
#include "IShape.h" 

class Memento {
public:
    explicit Memento(std::vector<std::unique_ptr<IShape>> state)
        : m_state(std::move(state)) { }

    const std::vector<std::unique_ptr<IShape>>& GetState() const { return m_state; }

private:
    std::vector<std::unique_ptr<IShape>> m_state;
};
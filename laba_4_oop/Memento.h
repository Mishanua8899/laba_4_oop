#pragma once
#include <vector>
#include <memory>
#include <set>
#include "IShape.h" 

class Memento {
public:
    Memento(std::vector<std::unique_ptr<IShape>> state,
        std::set<size_t> selectedIndices)
        : m_state(std::move(state))
        , m_selectedIndices(std::move(selectedIndices)) {
    }

    const std::vector<std::unique_ptr<IShape>>& GetState() const { return m_state; }
    const std::set<size_t>& GetSelectedIndices() const { return m_selectedIndices; }

private:
    std::vector<std::unique_ptr<IShape>> m_state;
    std::set<size_t> m_selectedIndices;
};
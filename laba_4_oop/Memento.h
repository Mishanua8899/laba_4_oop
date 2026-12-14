#pragma once
#include <vector>
#include <memory>
#include <set>
#include "IShape.h"

struct SelectionSnapshot {
    std::set<size_t> indices;
    bool ungrouped = false;
};

class Memento {
public:
    Memento(std::vector<std::unique_ptr<IShape>> state, SelectionSnapshot selection)
        : m_state(std::move(state)), m_selection(std::move(selection)) {
    }
    const std::vector<std::unique_ptr<IShape>>& GetState() const { return m_state; }
    const SelectionSnapshot& GetSelection() const { return m_selection; }

private:
    std::vector<std::unique_ptr<IShape>> m_state;
    SelectionSnapshot m_selection;
};
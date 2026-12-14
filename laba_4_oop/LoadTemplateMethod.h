#pragma once
#include "IShape.h"
#include "ShapeBuilder.h"
#include <memory>
#include <istream>
#include <string>
#include <vector>
class LoadTemplateMethod {
public:
    virtual ~LoadTemplateMethod() = default;
    std::vector<std::unique_ptr<IShape>> Load(const std::string& path) const;
protected:
    virtual std::string ReadPayload(const std::string& path) const = 0;
private:
    void ReadShape(std::istream& input, std::vector<std::unique_ptr<IShape>>& result) const;
    ShapeBuilder m_builder;
};
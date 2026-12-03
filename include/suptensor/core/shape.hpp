#pragma once

#include <cstddef>
#include <initializer_list>
#include <vector>

namespace suptensor {

class Shape {
public:
    Shape() = default;
    Shape(std::initializer_list<std::size_t> dimensions);
    explicit Shape(std::vector<std::size_t> dimensions);

    std::size_t rank() const;
    std::size_t numel() const;

    std::size_t operator[](std::size_t index) const;

    const std::vector<std::size_t>& dimensions() const;

private:
    std::vector<std::size_t> dimensions_;
};

}

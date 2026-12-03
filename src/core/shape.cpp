#include "suptensor/core/shape.hpp"

#include <numeric>

namespace suptensor {

Shape::Shape(std::initializer_list<std::size_t> dimensions)
    : dimensions_(dimensions) {}

Shape::Shape(std::vector<std::size_t> dimensions)
    : dimensions_(std::move(dimensions)) {}

std::size_t Shape::rank() const {
    return dimensions_.size();
}

std::size_t Shape::numel() const {
    return std::accumulate(
        dimensions_.begin(),
        dimensions_.end(),
        std::size_t{1},
        std::multiplies<>()
    );
}

std::size_t Shape::operator[](std::size_t index) const {
    return dimensions_.at(index);
}

const std::vector<std::size_t>& Shape::dimensions() const {
    return dimensions_;
}

}

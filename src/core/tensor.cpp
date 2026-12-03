#include "suptensor/core/tensor.hpp"

#include <stdexcept>

namespace suptensor {

Tensor::Tensor(Shape shape, Device device)
    : shape_(std::move(shape)),
      device_(device),
      storage_(std::make_shared<Storage>(
          shape_.numel() * sizeof(float), device
      )) {}

const Shape& Tensor::shape() const {
    return shape_;
}

Device Tensor::device() const {
    return device_;
}

std::size_t Tensor::numel() const {
    return shape_.numel();
}

float* Tensor::data() {
    return static_cast<float*>(storage_->data());
}

const float* Tensor::data() const {
    return static_cast<const float*>(storage_->data());
}

}

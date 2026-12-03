#pragma once

#include "device.hpp"
#include "shape.hpp"
#include "storage.hpp"

#include <memory>

namespace suptensor {

class Tensor {
public:
    explicit Tensor(Shape shape, Device device = Device::cpu());

    const Shape& shape() const;
    Device device() const;

    std::size_t numel() const;

    float* data();
    const float* data() const;

private:
    Shape shape_;
    Device device_;
    std::shared_ptr<Storage> storage_;
};

}

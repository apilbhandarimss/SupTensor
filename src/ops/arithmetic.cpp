#include "suptensor/ops/arithmetic.hpp"
#include "suptensor/backend/backend.hpp"

#include <stdexcept>

namespace suptensor::ops {

Tensor add(const Tensor& a, const Tensor& b) {
    if (a.numel() != b.numel()) {
        throw std::invalid_argument("Tensor size mismatch.");
    }

    if (a.device().type != b.device().type) {
        throw std::invalid_argument("Device mismatch.");
    }

    Tensor output(a.shape(), a.device());

    if (a.device().type == DeviceType::CPU) {
        backend::add_cpu(a, b, output);
    } else {
        throw std::runtime_error("CUDA addition not implemented.");
    }

    return output;
}

}

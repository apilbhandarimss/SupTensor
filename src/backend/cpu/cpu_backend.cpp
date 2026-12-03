#include "suptensor/backend/backend.hpp"

#include <stdexcept>

namespace suptensor::backend {

void add_cpu(const Tensor& a, const Tensor& b, Tensor& output) {
    if (a.numel() != b.numel() || a.numel() != output.numel()) {
        throw std::invalid_argument("Tensor size mismatch.");
    }

    if (a.device().type != DeviceType::CPU ||
        b.device().type != DeviceType::CPU ||
        output.device().type != DeviceType::CPU) {
        throw std::invalid_argument("CPU backend requires CPU tensors.");
    }

    const float* x = a.data();
    const float* y = b.data();
    float* out = output.data();

    #pragma omp parallel for
    for (long long i = 0; i < static_cast<long long>(a.numel()); ++i) {
        out[i] = x[i] + y[i];
    }
}

}

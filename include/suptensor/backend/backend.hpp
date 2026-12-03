#pragma once

#include "../core/tensor.hpp"

namespace suptensor::backend {

void add_cpu(const Tensor& a, const Tensor& b, Tensor& output);

}

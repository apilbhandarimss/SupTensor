#include <suptensor/suptensor.hpp>

#include <iostream>

int main() {
    using namespace suptensor;

    Tensor a(Shape{2, 3});
    Tensor b(Shape{2, 3});

    for (std::size_t i = 0; i < a.numel(); ++i) {
        a.data()[i] = static_cast<float>(i);
        b.data()[i] = static_cast<float>(i * 2);
    }

    Tensor result = ops::add(a, b);

    for (std::size_t i = 0; i < result.numel(); ++i) {
        std::cout << result.data()[i] << " ";
    }

    std::cout << '\n';
    return 0;
}

#include "suptensor/core/storage.hpp"

#include <stdexcept>

namespace suptensor {

Storage::Storage(std::size_t bytes, Device device)
    : device_(device), bytes_(bytes) {

    if (device.type != DeviceType::CPU) {
        throw std::runtime_error(
            "CUDA storage allocation is not implemented yet."
        );
    }

    host_data_.resize(bytes);
}

void* Storage::data() {
    return host_data_.data();
}

const void* Storage::data() const {
    return host_data_.data();
}

std::size_t Storage::size() const {
    return bytes_;
}

Device Storage::device() const {
    return device_;
}

}

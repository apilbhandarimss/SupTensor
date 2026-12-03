#pragma once

#include "device.hpp"

#include <cstddef>
#include <memory>
#include <vector>

namespace suptensor {

class Storage {
public:
    Storage(std::size_t bytes, Device device);

    void* data();
    const void* data() const;

    std::size_t size() const;
    Device device() const;

private:
    std::vector<std::byte> host_data_;
    Device device_;
    std::size_t bytes_;
};

}

#pragma once

namespace suptensor {

enum class DeviceType {
    CPU,
    CUDA
};

struct Device {
    DeviceType type = DeviceType::CPU;
    int index = 0;

    static Device cpu() {
        return {DeviceType::CPU, 0};
    }

    static Device cuda(int index = 0) {
        return {DeviceType::CUDA, index};
    }
};

}

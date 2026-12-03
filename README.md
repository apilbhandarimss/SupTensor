# SupTensor

A tensor computation library written in C++20 and CUDA.

## Features

- CPU tensor operations
- CUDA backend foundation
- Multidimensional tensor shapes
- Device abstraction
- Backend dispatch architecture

## Build

```bash
cmake -S . -B build
cmake --build build -j$(nproc)
```

## Run example

```bash
./build/examples/suptensor_basic
```

## Requirements

- CMake 3.24+
- C++20 compiler
- NVIDIA CUDA Toolkit (optional)
- OpenMP (optional)

## License

MIT

cmake_minimum_required(VERSION 3.24)

project(SupTensor
    VERSION 0.1.0
    DESCRIPTION "A C++ and CUDA tensor computation library"
    LANGUAGES CXX
)

option(SUPTENSOR_ENABLE_CUDA "Enable CUDA backend" ON)
option(SUPTENSOR_BUILD_EXAMPLES "Build examples" ON)
option(SUPTENSOR_BUILD_TESTS "Build tests" ON)
option(SUPTENSOR_ENABLE_OPENMP "Enable OpenMP" ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(suptensor
    src/core/shape.cpp
    src/core/storage.cpp
    src/core/tensor.cpp
    src/backend/backend.cpp
    src/backend/cpu/cpu_backend.cpp
    src/ops/arithmetic.cpp
)

target_include_directories(suptensor
    PUBLIC ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(suptensor PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra -Wpedantic>
)

# OpenMP
if(SUPTENSOR_ENABLE_OPENMP)
    find_package(OpenMP QUIET)
    if(OpenMP_CXX_FOUND)
        target_link_libraries(suptensor PUBLIC OpenMP::OpenMP_CXX)
    endif()
endif()

# CUDA
if(SUPTENSOR_ENABLE_CUDA)
    include(CheckLanguage)
    check_language(CUDA)

    if(CMAKE_CUDA_COMPILER)
        enable_language(CUDA)
        find_package(CUDAToolkit REQUIRED)

        target_sources(suptensor PRIVATE
            src/backend/cuda/cuda_backend.cu
        )

        target_compile_definitions(suptensor PUBLIC
            SUPTENSOR_HAS_CUDA
        )

        target_link_libraries(suptensor PUBLIC CUDA::cudart)

        set_target_properties(suptensor PROPERTIES
            CUDA_STANDARD 20
            CUDA_STANDARD_REQUIRED ON
            CUDA_SEPARABLE_COMPILATION ON
        )

        message(STATUS "SupTensor CUDA backend enabled")
    else()
        message(WARNING "CUDA compiler not found. Building CPU backend only.")
    endif()
endif()

if(SUPTENSOR_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(SUPTENSOR_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

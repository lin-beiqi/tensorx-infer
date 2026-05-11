cmake_minimum_required(VERSION 3.18)
project(tensorx-infer VERSION 0.0.1 LANGUAGES CXX CUDA)

# 使用 C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 开启 CUDA 支持，查找 CUDA Toolkit
enable_language(CUDA)
find_package(CUDAToolkit REQUIRED)

# 添加库目标（先只是一个空壳）
add_library(tensorx STATIC
    src/empty.cu          # 稍后创建一个空的 .cu 文件，确保 CUDA 编译器能工作
)
target_include_directories(tensorx PUBLIC include)
target_link_libraries(tensorx PUBLIC CUDA::cudart)

# 启用测试
enable_testing()
add_subdirectory(tests/cpp)

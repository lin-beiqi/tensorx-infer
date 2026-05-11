# 要求CMake最低版本 ≥3.18
cmake_minimum_required(VERSION 3.18)
# 只声明C++语言，CUDA改为可选
project(tensorx-infer VERSION 0.0.1 LANGUAGES CXX)

# 强制使用 C++17 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 【可选启用CUDA】：本地有就开，云端没有就自动跳过
include(CheckLanguage)
check_language(CUDA)
if(CMAKE_CUDA_COMPILER)
  enable_language(CUDA)
  find_package(CUDAToolkit REQUIRED)
  add_definitions(-DHAVE_CUDA)
else()
  message(STATUS "CUDA not found, building CPU-only version")
endif()

# 创建库（如果有CUDA就包含empty.cu，没有就只创建空库）
add_library(tensorx STATIC
  $<$<BOOL:${HAVE_CUDA}>:src/empty.cu>
)

# 指定头文件目录
target_include_directories(tensorx PUBLIC include)

# 有CUDA才链接CUDA库
if(HAVE_CUDA)
  target_link_libraries(tensorx PUBLIC CUDA::cudart)
endif()

# 启用测试
enable_testing()
add_subdirectory(tests/cpp)


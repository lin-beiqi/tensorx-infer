cmake_minimum_required(VERSION 3.18)
project(tensorx-infer VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 可选启用 CUDA
include(CheckLanguage)
check_language(CUDA)
if(CMAKE_CUDA_COMPILER)
  enable_language(CUDA)
  find_package(CUDAToolkit REQUIRED)
  add_definitions(-DHAVE_CUDA)
else()
  message(STATUS "CUDA not found, building CPU-only version")
endif()

# 核心修复：empty.cpp 必选（保底），empty.cu 仅CUDA可用
add_library(tensorx STATIC
    src/empty.cpp          # 永远存在的CPU文件
    $<$<BOOL:${HAVE_CUDA}>:src/empty.cu>
)

target_include_directories(tensorx PUBLIC include)

if(HAVE_CUDA)
  target_link_libraries(tensorx PUBLIC CUDA::cudart)
endif()

enable_testing()
add_subdirectory(tests/cpp)


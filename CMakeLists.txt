# 要求CMake最低版本 ≥3.18（步骤0的环境要求）
cmake_minimum_required(VERSION 3.18)
# 定义项目名、版本、支持的语言：C++(CXX) + CUDA
project(tensorx-infer VERSION 0.0.1 LANGUAGES CXX CUDA)

# 强制使用 C++17 标准（项目要求）
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 启用CUDA语言支持（现代CMake写法，替代老旧手动配置）
enable_language(CUDA)
# 自动查找系统安装的CUDA Toolkit（必须安装才能通过）
find_package(CUDAToolkit REQUIRED)

# 核心：创建静态库 tensorx，源文件是 src/empty.cu（空CUDA文件）
add_library(tensorx STATIC
    src/empty.cu
)

# 指定库的头文件目录（让编译器找到 include 文件夹）
target_include_directories(tensorx PUBLIC include)

# 链接CUDA运行时库（GPU代码必备依赖）
target_link_libraries(tensorx PUBLIC CUDA::cudart)

# 启用测试功能
enable_testing()
# 加载C++测试目录的配置
add_subdirectory(tests/cpp)


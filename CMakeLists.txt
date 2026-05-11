# 指定CMake的最低支持版本为3.18，低于此版本会报错
cmake_minimum_required(VERSION 3.18)
# 定义项目名称、版本号，仅声明使用C++语言（CUDA设为可选）
project(tensorx-infer VERSION 0.0.1 LANGUAGES CXX)

# 设置项目使用的C++标准为C++17
set(CMAKE_CXX_STANDARD 17)
# 强制要求必须支持C++17，不支持则编译失败
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含CMake内置模块，用于检查系统支持的编程语言
include(CheckLanguage)
# 检查当前环境是否存在CUDA编译器（nvcc）
check_language(CUDA)
# 判断：如果系统中找到了CUDA编译器
if(CMAKE_CUDA_COMPILER)
  # 启用CUDA语言支持
  enable_language(CUDA)
  # 查找系统安装的CUDA工具包，必须找到否则报错
  find_package(CUDAToolkit REQUIRED)
  # 定义宏HAVE_CUDA，用于标记CUDA可用
  add_definitions(-DHAVE_CUDA)
else()
  # 如果未找到CUDA，打印提示信息，仅编译CPU版本
  message(STATUS "CUDA not found, building CPU-only version")
endif()

# 定义项目核心静态库：tensorx
# 静态库用于打包核心代码，供测试/上层程序调用
add_library(tensorx STATIC
    src/empty.cpp          # 保底的CPU空源文件，任何环境都参与编译
    $<$<BOOL:${HAVE_CUDA}>:src/empty.cu>  # 条件编译：仅CUDA可用时，编译CUDA空文件
)

# 指定库的公共头文件目录为include
# 让编译器能找到项目的头文件
target_include_directories(tensorx PUBLIC include)

# 判断：如果CUDA可用
if(HAVE_CUDA)
  # 为库链接CUDA运行时库（GPU代码必须依赖）
  target_link_libraries(tensorx PUBLIC CUDA::cudart)
endif()

# 启用CMake的测试功能
enable_testing()
# 加载C++测试模块的编译配置（进入tests/cpp目录）
add_subdirectory(tests/cpp)


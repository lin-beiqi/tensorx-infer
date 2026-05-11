# 查找系统安装的GoogleTest框架
find_package(GTest REQUIRED)

# 创建测试可执行文件 test_tensorx
add_executable(test_tensorx
    test_main.cpp  # 后续会写测试代码，现在先占位
)

# 链接我们的tensorx库 + GoogleTest库
target_link_libraries(test_tensorx PRIVATE tensorx GTest::GTest)

# 注册测试，让CTest可以自动运行
add_test(NAME CppTests COMMAND test_tensorx)


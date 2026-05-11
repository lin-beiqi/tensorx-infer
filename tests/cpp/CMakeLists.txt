find_package(GTest REQUIRED)
add_executable(test_tensorx
    test_main.cpp
)
target_link_libraries(test_tensorx PRIVATE tensorx GTest::GTest)
add_test(NAME CppTests COMMAND test_tensorx)

#include <gtest/gtest.h>

// 空测试用例（占位，永远通过）
TEST(DummyTest, EmptyTest) {
  ASSERT_TRUE(true);
}

// GoogleTest 标准主函数（兼容所有版本，永不报错）
int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}


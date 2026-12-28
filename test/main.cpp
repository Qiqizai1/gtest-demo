// 测试入口：使用 gtest 提供的 main，无需自己写 main 函数。
#include "gtest/gtest.h"

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

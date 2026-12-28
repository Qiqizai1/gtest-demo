#include "StringUtil.h"
#include "gtest/gtest.h"

// 字符串工具测试：演示字符串 / 布尔断言。
TEST(StringUtilTest, Reverse) {
    EXPECT_EQ("olleh", StringUtil::reverse("hello"));
    EXPECT_EQ("", StringUtil::reverse(""));
}

TEST(StringUtilTest, IsBlank) {
    EXPECT_TRUE(StringUtil::isBlank(""));
    EXPECT_TRUE(StringUtil::isBlank("   "));
    EXPECT_TRUE(StringUtil::isBlank("\t"));
    EXPECT_FALSE(StringUtil::isBlank("abc"));
}

TEST(StringUtilTest, Capitalize) {
    EXPECT_EQ("Java", StringUtil::capitalize("java"));
    EXPECT_EQ("Hello", StringUtil::capitalize("hello"));
}

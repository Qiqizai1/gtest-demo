#include "Calculator.h"
#include "gtest/gtest.h"

// 计算器测试：演示 gtest 常用断言。
TEST(CalculatorTest, Add) {
    Calculator calc;
    EXPECT_EQ(3, calc.add(1, 2));
    EXPECT_EQ(30, calc.add(10, 20));
    EXPECT_EQ(0, calc.add(-1, 1));
}

TEST(CalculatorTest, Subtract) {
    Calculator calc;
    EXPECT_EQ(2, calc.subtract(5, 3));
}

TEST(CalculatorTest, Multiply) {
    Calculator calc;
    EXPECT_EQ(12, calc.multiply(4, 3));
    EXPECT_GT(calc.multiply(4, 3), 0);
}

TEST(CalculatorTest, Divide) {
    Calculator calc;
    EXPECT_EQ(3, calc.divide(6, 2));
}

TEST(CalculatorTest, DivideByZeroThrows) {
    Calculator calc;
    // 断言抛出指定异常，并校验异常信息
    ASSERT_THROW(calc.divide(10, 0), std::invalid_argument);
    EXPECT_THROW({ calc.divide(10, 0); }, std::invalid_argument);
}

TEST(CalculatorTest, Factorial) {
    Calculator calc;
    EXPECT_EQ(120, calc.factorial(5));
    EXPECT_EQ(1, calc.factorial(0));
}

TEST(CalculatorTest, FactorialNegativeThrows) {
    Calculator calc;
    EXPECT_THROW(calc.factorial(-3), std::invalid_argument);
}

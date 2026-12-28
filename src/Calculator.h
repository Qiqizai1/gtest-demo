#ifndef CALCULATOR_H
#define CALCULATOR_H

// 课堂演示用：最简单的计算器，供 gtest 测试调用。
class Calculator {
public:
    int add(int a, int b);
    int subtract(int a, int b);
    int multiply(int a, int b);
    int divide(int a, int b);   // 除数为 0 时抛出 std::invalid_argument
    long long factorial(int n); // 负数抛出 std::invalid_argument
};

#endif

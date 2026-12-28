#include "Calculator.h"
#include <stdexcept>

int Calculator::add(int a, int b) { return a + b; }

int Calculator::subtract(int a, int b) { return a - b; }

int Calculator::multiply(int a, int b) { return a * b; }

int Calculator::divide(int a, int b) {
    if (b == 0) {
        throw std::invalid_argument("除数不能为 0");
    }
    return a / b;
}

long long Calculator::factorial(int n) {
    if (n < 0) {
        throw std::invalid_argument("阶乘不支持负数");
    }
    long long result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}

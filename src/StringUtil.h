#ifndef STRING_UTIL_H
#define STRING_UTIL_H

#include <string>

// 字符串工具类，演示字符串相关断言。
class StringUtil {
public:
    static std::string reverse(const std::string& input);
    static bool isBlank(const std::string& input);
    static std::string capitalize(const std::string& input);
};

#endif

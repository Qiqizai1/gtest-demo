#include "StringUtil.h"
#include <algorithm>

std::string StringUtil::reverse(const std::string& input) {
    std::string s = input;
    std::reverse(s.begin(), s.end());
    return s;
}

bool StringUtil::isBlank(const std::string& input) {
    for (std::size_t i = 0; i < input.size(); ++i) {
        if (!std::isspace(static_cast<unsigned char>(input[i]))) {
            return false;
        }
    }
    return true;
}

std::string StringUtil::capitalize(const std::string& input) {
    if (input.empty()) {
        return input;
    }
    std::string s = input;
    s[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(s[0])));
    return s;
}

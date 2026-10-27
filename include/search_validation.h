// 搜索输入校验接口；这里只声明函数，具体实现位于 src/search_validation.cpp。
// Search-input validation interface; the implementation is in src/search_validation.cpp.
#pragma once

#include <string>

// 空字符串返回 false，非空字符串返回 true；当前不进行空白字符归一化。
// Return false for an empty string and true otherwise; no whitespace normalization is performed.
bool isValidSearchKeyword(const std::string& keyword);

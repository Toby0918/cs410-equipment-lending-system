#include "search_validation.h"

// Validate that search input is nonempty; this function does not query inventory.
// 校验搜索输入是否非空；此函数只检查输入，不查询库存。
bool isValidSearchKeyword(const std::string& keyword)
{
    // empty() is true for an empty string; negation marks an empty keyword as invalid.
    // empty() 在字符串为空时返回 true；取反后，空关键词被判定为无效。
    return !keyword.empty();
}

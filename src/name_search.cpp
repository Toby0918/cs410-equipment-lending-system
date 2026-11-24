#include "name_search.h"

#include <cctype>

// Match names without considering English letter case.
// 匹配名称时忽略英文字母大小写。
bool matchesEquipmentName(
    const std::string& equipmentName,
    const std::string& keyword
)
{
    // Find the first character that is not an ordinary space.
    // 找到第一个不是普通空格的字符。
    const auto firstNonSpace = keyword.find_first_not_of(' ');

    // Reject empty keywords and keywords containing only spaces.
    // 拒绝空关键词和纯空格关键词。
    if (firstNonSpace == std::string::npos)
    {
        return false;
    }

    const auto lastNonSpace = keyword.find_last_not_of(' ');

    std::string normalizedName = equipmentName;
    std::string normalizedKeyword = keyword.substr(
        firstNonSpace,
        lastNonSpace - firstNonSpace + 1
    );

    for (char& ch : normalizedName)
    {
        ch = static_cast<char>(
            std::tolower(static_cast<unsigned char>(ch))
        );
    }

    for (char& ch : normalizedKeyword)
    {
        ch = static_cast<char>(
            std::tolower(static_cast<unsigned char>(ch))
        );
    }

    return normalizedName.find(normalizedKeyword) != std::string::npos;
}
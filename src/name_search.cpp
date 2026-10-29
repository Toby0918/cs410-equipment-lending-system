#include "name_search.h"

#include <cctype>

// Match names without considering English letter case.
// 匹配名称时忽略英文字母大小写。
bool matchesEquipmentName(
    const std::string& equipmentName,
    const std::string& keyword
)
{
    // Reject empty keywords and keywords containing only ordinary spaces.
    // 拒绝空关键词和只包含普通空格的关键词。
    if (keyword.find_first_not_of(' ') == std::string::npos)
    {
        return false;
    }

    std::string normalizedName = equipmentName;
    std::string normalizedKeyword = keyword;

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
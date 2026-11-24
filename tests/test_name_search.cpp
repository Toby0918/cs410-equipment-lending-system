#include <gtest/gtest.h>
#include "name_search.h"

// A keyword contained within the equipment name should match.
// 关键词出现在设备名称中时，应当匹配成功。
TEST(NameSearch, MatchesPartialName)
{
    EXPECT_TRUE(matchesEquipmentName("digital camera", "camera"));
}

// A keyword absent from the equipment name should not match.
// 关键词不在设备名称中时，应当返回 false。
TEST(NameSearch, DoesNotMatchAbsentKeyword)
{
    EXPECT_FALSE(matchesEquipmentName("digital camera", "laptop"));
}

// Letter case should not affect name matching.
// 字母大小写不同不应影响名称匹配。
TEST(NameSearch, MatchesIgnoringCase)
{
    EXPECT_TRUE(matchesEquipmentName("Digital Camera", "cAmErA"));
}

// An empty keyword should not match.
// 空关键词不应匹配。
TEST(NameSearch, RejectsEmptyKeyword)
{
    EXPECT_FALSE(matchesEquipmentName("digital camera", ""));
}

// A keyword containing only ordinary spaces should not match.
// 只包含普通空格的关键词不应匹配。
TEST(NameSearch, RejectsSpacesOnlyKeyword)
{
    EXPECT_FALSE(matchesEquipmentName("digital camera", " "));
}

// Ordinary spaces around the keyword should not affect matching.
// 关键词首尾的普通空格不应影响匹配。
TEST(NameSearch, TrimsSurroundingSpaces)
{
    EXPECT_TRUE(matchesEquipmentName("digital camera", "  CAMERA  "));
}
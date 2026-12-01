#include <gtest/gtest.h>
#include "search_validation.h"

// Cover the empty-input requirement in Issue #1: reject an empty search keyword.
// 对应 Issue #1 的空输入要求：搜索校验函数必须拒绝空关键词。
TEST(SearchValidation, RejectsEmptyKeyword)
{
    EXPECT_FALSE(isValidSearchKeyword(""));
}

// Accept a normal keyword so an implementation that always returns false is caught.
// 正常关键词应通过校验，防止函数因始终返回 false 而误拒绝有效输入。
TEST(SearchValidation, AcceptsNormalKeyword)
{
    EXPECT_TRUE(isValidSearchKeyword("camera"));
}

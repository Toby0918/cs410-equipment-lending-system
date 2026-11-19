#include <gtest/gtest.h>

// GoogleTest 接入练习：检查断言能够执行，不用于验证设备借用业务规则。
// GoogleTest setup exercise: verify assertion execution, not equipment-lending business rules.
TEST(GoogleTestSetup, ComparesValues)
{
    EXPECT_EQ(2 + 3, 5);
}

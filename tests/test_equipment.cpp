#include <gtest/gtest.h>

#include <stdexcept>

#include "Equipment.h"

namespace
{

// Create a fresh sample item in the default Available state.
// 创建一件初始状态默认为可借的示例设备。
Equipment sampleItem()
{
    return Equipment("CAM-001", "digital camera", "Camera", "EOS R50", "SN-100");
}

}

TEST(Equipment, ReadsTheFieldsUsedToCreateAnItem)
{
    const Equipment item = sampleItem();

    EXPECT_EQ(item.getAssetTag(), "CAM-001");
    EXPECT_EQ(item.getName(), "digital camera");
    EXPECT_EQ(item.getModel(), "EOS R50");
    EXPECT_EQ(item.getSerialNumber(), "SN-100");
    EXPECT_EQ(item.getCategory(), "Camera");
    EXPECT_EQ(item.getStatus(), EquipmentStatus::Available);
    EXPECT_TRUE(item.isAvailable());
}

// Validate both required identity fields with empty or whitespace-only input.
// 用空字符串和纯空白输入检查两个必填的标识字段。
TEST(Equipment, RejectsBlankIdentity)
{
    EXPECT_THROW(
        Equipment("", "digital camera", "Camera", "EOS R50", "SN-100"),
        std::runtime_error);
    EXPECT_THROW(
        Equipment("   ", "digital camera", "Camera", "EOS R50", "SN-100"),
        std::runtime_error);
    EXPECT_THROW(
        Equipment("CAM-001", "", "Camera", "EOS R50", "SN-100"),
        std::runtime_error);
    EXPECT_THROW(
        Equipment("CAM-001", " \t\n", "Camera", "EOS R50", "SN-100"),
        std::runtime_error);
}

TEST(Equipment, KeepsANameThatContainsSpaces)
{
    const Equipment item("CAM-001", "digital camera", "Camera", "EOS R50", "SN-100");

    EXPECT_EQ(item.getName(), "digital camera");
}

TEST(Equipment, CheckoutAndGoodReturn)
{
    Equipment item = sampleItem();

    item.markCheckedOut();
    EXPECT_EQ(item.getStatus(), EquipmentStatus::OnLoan);
    EXPECT_FALSE(item.isAvailable());
    // Repeating checkout while the item is on loan is invalid.
    // 设备处于借出状态时，重复借出应被拒绝。
    EXPECT_THROW(item.markCheckedOut(), std::runtime_error);

    item.markReturned(ReturnCondition::Good);
    EXPECT_EQ(item.getStatus(), EquipmentStatus::Available);
    EXPECT_THROW(item.markReturned(ReturnCondition::Good), std::runtime_error);
}

TEST(Equipment, DamagedReturnsStayOutOfCirculation)
{
    // Every non-good return condition keeps the item out of circulation.
    // 所有状况异常的归还都应让设备暂停出借。
    const ReturnCondition damagedConditions[] =
    {
        ReturnCondition::MinorDamage,
        ReturnCondition::MajorDamage,
        ReturnCondition::MissingParts
    };

    for (ReturnCondition condition : damagedConditions)
    {
        Equipment item = sampleItem();
        item.markCheckedOut();
        item.markReturned(condition);

        EXPECT_EQ(item.getStatus(), EquipmentStatus::UnderMaintenance);
        EXPECT_FALSE(item.isAvailable());
        EXPECT_THROW(item.markCheckedOut(), std::runtime_error);
    }
}

TEST(Equipment, StaffCanMarkMaintainedItemDamaged)
{
    Equipment item = sampleItem();
    item.markCheckedOut();
    item.markReturned(ReturnCondition::MajorDamage);

    item.markDamaged();
    EXPECT_EQ(item.getStatus(), EquipmentStatus::Damaged);
    EXPECT_THROW(item.markDamaged(), std::runtime_error);
    EXPECT_THROW(item.markCheckedOut(), std::runtime_error);
}

TEST(Equipment, LoadedOnLoanItemCanBeReturned)
{
    Equipment item(
        "CAM-001",
        "digital camera",
        "Camera",
        "EOS R50",
        "SN-100",
        EquipmentStatus::OnLoan
    );

    EXPECT_FALSE(item.isAvailable());
    item.markReturned(ReturnCondition::Good);
    EXPECT_TRUE(item.isAvailable());
}

#include <gtest/gtest.h>

#include <stdexcept>

#include "Equipment.h"

namespace
{

Equipment sampleItem()
{
    return Equipment("CAM-001", "digital camera", "Camera", "EOS R50", "SN-100");
}

} // namespace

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
    EXPECT_THROW(item.markCheckedOut(), std::runtime_error);

    item.markReturned(ReturnCondition::Good);
    EXPECT_EQ(item.getStatus(), EquipmentStatus::Available);
    EXPECT_THROW(item.markReturned(ReturnCondition::Good), std::runtime_error);
}

TEST(Equipment, DamagedReturnsStayOutOfCirculation)
{
    const ReturnCondition damagedConditions[] = {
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
        EquipmentStatus::OnLoan);

    EXPECT_FALSE(item.isAvailable());
    item.markReturned(ReturnCondition::Good);
    EXPECT_TRUE(item.isAvailable());
}

#include <gtest/gtest.h>

#include <stdexcept>
#include <type_traits>

#include "Equipment.h"
#include "EquipmentInventory.h"
#include "EquipmentType.h"

namespace
{

static_assert(!std::is_copy_assignable_v<Equipment>);
static_assert(!std::is_move_assignable_v<Equipment>);

class EquipmentInventoryTest : public ::testing::Test
{
protected:
    EquipmentInventoryTest()
    {
        inventory.addType(EquipmentType("Camera", 7));
        inventory.add(Equipment("CAM-001", "Canon EOS R50", "Camera", "EOS R50", "SN-1001"));
    }

    EquipmentInventory inventory;
};

}

TEST_F(EquipmentInventoryTest, AddedItemCanBeFoundByAssetTag)
{
    const Equipment* item = inventory.findByAssetTag("CAM-001");
    ASSERT_NE(item, nullptr);
    EXPECT_EQ(item->getName(), "Canon EOS R50");
    EXPECT_EQ(item->getStatus(), EquipmentStatus::Available);
    EXPECT_EQ(inventory.findByAssetTag("CAM-999"), nullptr);
}

TEST_F(EquipmentInventoryTest, AddRejectsDuplicateAssetTag)
{
    EXPECT_THROW(inventory.add(Equipment("CAM-001", "Sony A7", "Camera", "A7 IV", "SN-9999")),
                 std::runtime_error);
    EXPECT_EQ(inventory.findByAssetTag("CAM-001")->getName(), "Canon EOS R50");
}

TEST_F(EquipmentInventoryTest, AddRejectsCategoryNotInCatalog)
{
    EXPECT_THROW(inventory.add(Equipment("DRN-001", "DJI Mini 4", "Drone", "Mini 4", "SN-3001")),
                 std::runtime_error);
    EXPECT_EQ(inventory.findByAssetTag("DRN-001"), nullptr);
}

TEST_F(EquipmentInventoryTest, AddRejectsBlankSerialNumber)
{
    EXPECT_THROW(inventory.add(Equipment("CAM-002", "Canon EOS R50", "Camera", "EOS R50", "")),
                 std::runtime_error);
    EXPECT_THROW(inventory.add(Equipment("CAM-002", "Canon EOS R50", "Camera", "EOS R50", "\v\f")),
                 std::runtime_error);
    EXPECT_EQ(inventory.findByAssetTag("CAM-002"), nullptr);
}

TEST_F(EquipmentInventoryTest, AddRejectsItemThatIsNotAvailable)
{
    EXPECT_THROW(inventory.add(Equipment("CAM-002", "Canon EOS R50", "Camera", "EOS R50", "SN-1002",
                                         EquipmentStatus::Retired)),
                 std::runtime_error);
    EXPECT_EQ(inventory.findByAssetTag("CAM-002"), nullptr);
}

TEST_F(EquipmentInventoryTest, ChangesThroughFoundItemAreKept)
{
    Equipment* item = inventory.findByAssetTag("CAM-001");
    ASSERT_NE(item, nullptr);
    inventory.add(Equipment("CAM-002", "Canon EOS R50", "Camera", "EOS R50", "SN-1002"));
    item->markCheckedOut();

    const EquipmentInventory& readOnly = inventory;
    EXPECT_EQ(readOnly.findByAssetTag("CAM-001")->getStatus(), EquipmentStatus::OnLoan);
    EXPECT_EQ(readOnly.findByAssetTag("CAM-002")->getStatus(), EquipmentStatus::Available);
}

TEST_F(EquipmentInventoryTest, GetTypeFindsTypeByCategory)
{
    const EquipmentType* type = inventory.getType("Camera");
    ASSERT_NE(type, nullptr);
    EXPECT_EQ(type->getMaxLoanDays(), 7);
    EXPECT_EQ(inventory.getType("Drone"), nullptr);
}

TEST_F(EquipmentInventoryTest, AddTypeRejectsDuplicateName)
{
    EXPECT_THROW(inventory.addType(EquipmentType("Camera", 14)), std::runtime_error);
    EXPECT_EQ(inventory.getType("Camera")->getMaxLoanDays(), 7);
}

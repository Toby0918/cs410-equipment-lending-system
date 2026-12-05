#include <gtest/gtest.h>

#include <optional>
#include <vector>

#include "Equipment.h"
#include "Loan.h"
#include "ReturnRecord.h"
#include "equipment_availability.h"
#include "return_processing.h"

namespace
{

std::vector<Equipment> makeInventory()
{
    return {
        {"CAM-001", "Digital Camera", "Camera", "EOS R50", "TEST-001"},
        {"CAM-002", "Action Camera", "Camera", "HERO12", "TEST-002", EquipmentStatus::OnLoan},
        {"AUD-001", "Microphone", "Audio", "Yeti", "TEST-003", EquipmentStatus::OnLoan},
        {"ACC-001", "Tripod", "Accessory", "Compact", "TEST-004", EquipmentStatus::Retired}
    };
}

}

TEST(EquipmentAvailability, ListsCurrentStatusWithoutFilters)
{
    const auto matches = filterEquipmentAvailability(makeInventory(), std::nullopt, "");

    ASSERT_EQ(matches.size(), 4u);
    EXPECT_EQ(matches[0].getStatus(), EquipmentStatus::Available);
    EXPECT_EQ(matches[1].getStatus(), EquipmentStatus::OnLoan);
    EXPECT_EQ(matches[3].getStatus(), EquipmentStatus::Retired);
}

TEST(EquipmentAvailability, FiltersByStatus)
{
    const auto matches = filterEquipmentAvailability(makeInventory(), EquipmentStatus::OnLoan, "");

    ASSERT_EQ(matches.size(), 2u);
    EXPECT_EQ(matches[0].getAssetTag(), "CAM-002");
    EXPECT_EQ(matches[1].getAssetTag(), "AUD-001");
}

TEST(EquipmentAvailability, FiltersByEquipmentType)
{
    const auto matches = filterEquipmentAvailability(makeInventory(), std::nullopt, "Camera");

    ASSERT_EQ(matches.size(), 2u);
    EXPECT_EQ(matches[0].getAssetTag(), "CAM-001");
    EXPECT_EQ(matches[1].getAssetTag(), "CAM-002");
}

TEST(EquipmentAvailability, CombinesFiltersAndReportsNoMatches)
{
    const auto inventory = makeInventory();
    const auto matches = filterEquipmentAvailability(inventory, EquipmentStatus::OnLoan, "Camera");

    ASSERT_EQ(matches.size(), 1u);
    EXPECT_EQ(matches[0].getAssetTag(), "CAM-002");
    EXPECT_TRUE(filterEquipmentAvailability(inventory, EquipmentStatus::Retired, "Camera").empty());
    EXPECT_TRUE(filterEquipmentAvailability(inventory, std::nullopt, "Unknown").empty());
}

TEST(EquipmentAvailability, GoodReturnMakesTheItemVisibleAsAvailable)
{
    auto inventory = makeInventory();
    Loan loan("L-0001", "CAM-002", "S-1001", Date(2026, 12, 1), Date(2026, 12, 8));

    processReturn(loan, inventory[1], ReturnRecord(Date(2026, 12, 2), ReturnCondition::Good));

    ASSERT_TRUE(loan.isClosed());
    const auto matches = filterEquipmentAvailability(inventory, EquipmentStatus::Available, "Camera");
    ASSERT_EQ(matches.size(), 2u);
    EXPECT_EQ(matches[1].getAssetTag(), "CAM-002");
    EXPECT_TRUE(filterEquipmentAvailability(inventory, EquipmentStatus::OnLoan, "Camera").empty());
}

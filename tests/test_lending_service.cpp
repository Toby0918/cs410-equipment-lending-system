#include <gtest/gtest.h>

#include <optional>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "Borrower.h"
#include "BorrowerRegistry.h"
#include "Equipment.h"
#include "EquipmentInventory.h"
#include "EquipmentType.h"
#include "LendingService.h"

namespace
{

static_assert(!std::is_copy_constructible_v<LendingService>);
static_assert(!std::is_copy_assignable_v<LendingService>);

const Date kNov2(2026, 11, 2);

// Cameras are 7-day loans for anyone. Laptops are 14-day loans for faculty only.
class LendingServiceTest : public ::testing::Test
{
protected:
    LendingServiceTest()
        : lending(inventory, borrowers)
    {
        inventory.addType(EquipmentType("Camera", 7));
        inventory.addType(EquipmentType("Laptop", 14, true));
        inventory.add(Equipment("CAM-001", "Canon EOS R50", "Camera", "EOS R50", "SN-1001"));
        inventory.add(Equipment("CAM-002", "Canon EOS R50", "Camera", "EOS R50", "SN-1002"));
        inventory.add(Equipment("LAP-001", "MacBook Pro", "Laptop", "MBP 14", "SN-2001"));
        borrowers.registerBorrower(Borrower("S-1001", "Sam Lee", "sam@example.edu", BorrowerType::Student));
        borrowers.registerBorrower(Borrower("F-2001", "Ana Ruiz", "ana@example.edu", BorrowerType::Faculty));
    }

    EquipmentStatus statusOf(const std::string& assetTag)
    {
        return inventory.findByAssetTag(assetTag)->getStatus();
    }

    EquipmentInventory inventory;
    BorrowerRegistry borrowers;
    LendingService lending;
};

}

TEST_F(LendingServiceTest, CheckOutCreatesLoanWithDueDateFromType)
{
    const Loan loan = lending.checkOut("CAM-001", "S-1001", kNov2);
    EXPECT_EQ(loan.getLoanId(), "L-0001");
    EXPECT_EQ(loan.getAssetTag(), "CAM-001");
    EXPECT_EQ(loan.getBorrowerId(), "S-1001");
    EXPECT_EQ(loan.getCheckoutDate(), kNov2);
    EXPECT_EQ(loan.getDueDate(), Date(2026, 11, 9));
    EXPECT_EQ(statusOf("CAM-001"), EquipmentStatus::OnLoan);
    EXPECT_EQ(lending.getLoanHistory().size(), 1u);
}

TEST_F(LendingServiceTest, CheckOutRejectsUnknownItemOrBorrower)
{
    EXPECT_THROW(lending.checkOut("CAM-999", "S-1001", kNov2), std::runtime_error);
    EXPECT_THROW(lending.checkOut("CAM-001", "S-9999", kNov2), std::runtime_error);
    EXPECT_EQ(statusOf("CAM-001"), EquipmentStatus::Available);
    EXPECT_TRUE(lending.getLoanHistory().empty());
}

// On loan, under maintenance, then damaged.
TEST_F(LendingServiceTest, CheckOutRejectsItemThatIsNotAvailable)
{
    const Date nov3(2026, 11, 3);
    lending.checkOut("CAM-001", "S-1001", kNov2);
    EXPECT_THROW(lending.checkOut("CAM-001", "F-2001", nov3), std::runtime_error);

    lending.checkOut("CAM-002", "S-1001", kNov2);
    lending.returnItem("CAM-002", "L-0002", ReturnRecord(nov3, ReturnCondition::MajorDamage, "Cracked lens"));
    EXPECT_THROW(lending.checkOut("CAM-002", "F-2001", nov3), std::runtime_error);

    inventory.findByAssetTag("CAM-002")->markDamaged();
    EXPECT_THROW(lending.checkOut("CAM-002", "F-2001", nov3), std::runtime_error);
    EXPECT_EQ(lending.getLoanHistory().size(), 2u);
}

TEST_F(LendingServiceTest, OpenLoanBlocksCheckoutEvenIfItemStatusWasReset)
{
    lending.checkOut("CAM-001", "S-1001", kNov2);
    inventory.findByAssetTag("CAM-001")->markReturned(ReturnCondition::Good);

    EXPECT_THROW(lending.checkOut("CAM-001", "F-2001", kNov2), std::runtime_error);
    EXPECT_EQ(lending.getLoanHistory().size(), 1u);
    EXPECT_EQ(lending.countActiveLoans("S-1001"), 1);
    EXPECT_EQ(lending.countActiveLoans("F-2001"), 0);
}

TEST_F(LendingServiceTest, FacultyOnlyTypeRejectsStudentButAllowsFaculty)
{
    EXPECT_THROW(lending.checkOut("LAP-001", "S-1001", kNov2), std::runtime_error);
    EXPECT_EQ(statusOf("LAP-001"), EquipmentStatus::Available);

    const Loan loan = lending.checkOut("LAP-001", "F-2001", kNov2);
    EXPECT_EQ(loan.getDueDate(), Date(2026, 11, 16));
}

TEST_F(LendingServiceTest, CheckOutRejectsSuspendedBorrower)
{
    borrowers.findById("S-1001")->setStatus(BorrowerStatus::Suspended);
    EXPECT_THROW(lending.checkOut("CAM-001", "S-1001", kNov2), std::runtime_error);
    EXPECT_EQ(statusOf("CAM-001"), EquipmentStatus::Available);
}

TEST_F(LendingServiceTest, CheckOutRejectsBorrowerAtLoanLimit)
{
    for (int i = 0; i <= kStudentMaxActiveLoans; ++i)
    {
        const std::string tag = "CAM-1" + std::to_string(i);
        inventory.add(Equipment(tag, "Canon EOS R50", "Camera", "EOS R50", "SN-" + tag));
    }
    for (int i = 0; i < kStudentMaxActiveLoans; ++i)
    {
        lending.checkOut("CAM-1" + std::to_string(i), "S-1001", kNov2);
    }

    const std::string oneMore = "CAM-1" + std::to_string(kStudentMaxActiveLoans);
    EXPECT_THROW(lending.checkOut(oneMore, "S-1001", kNov2), std::runtime_error);
    EXPECT_EQ(lending.countActiveLoans("S-1001"), kStudentMaxActiveLoans);
}

// A loan due Nov 9 blocks new checkouts from Nov 10, not on Nov 9.
TEST_F(LendingServiceTest, CheckOutRejectsBorrowerWithOverdueLoan)
{
    inventory.add(Equipment("CAM-003", "Canon EOS R50", "Camera", "EOS R50", "SN-1003"));
    const Loan overdue = lending.checkOut("CAM-001", "S-1001", kNov2);

    EXPECT_NO_THROW(lending.checkOut("CAM-002", "S-1001", Date(2026, 11, 9)));
    try
    {
        lending.checkOut("CAM-003", "S-1001", Date(2026, 11, 10));
        ADD_FAILURE() << "Checkout should reject an overdue borrower";
    }
    catch (const std::runtime_error& error)
    {
        EXPECT_NE(std::string(error.what()).find(overdue.getLoanId()), std::string::npos);
    }
    EXPECT_EQ(statusOf("CAM-003"), EquipmentStatus::Available);
    EXPECT_EQ(lending.getLoanHistory().size(), 2u);
}

TEST_F(LendingServiceTest, RejectedCheckOutDoesNotUseALoanId)
{
    EXPECT_THROW(lending.checkOut("LAP-001", "S-1001", kNov2), std::runtime_error);
    EXPECT_EQ(lending.checkOut("CAM-001", "S-1001", kNov2).getLoanId(), "L-0001");
}

TEST_F(LendingServiceTest, GoodReturnClosesLoanAndMakesItemAvailable)
{
    lending.checkOut("CAM-001", "S-1001", kNov2);
    lending.returnItem("CAM-001", "L-0001", ReturnRecord(Date(2026, 11, 8), ReturnCondition::Good));

    EXPECT_EQ(statusOf("CAM-001"), EquipmentStatus::Available);
    EXPECT_FALSE(lending.findActiveLoan("CAM-001").has_value());
    EXPECT_EQ(lending.countActiveLoans("S-1001"), 0);
    const std::vector<Loan> history = lending.getLoanHistory();
    ASSERT_EQ(history.size(), 1u);
    EXPECT_TRUE(history[0].isClosed());
}

TEST_F(LendingServiceTest, DamagedReturnSendsItemToMaintenance)
{
    lending.checkOut("CAM-001", "S-1001", kNov2);
    lending.returnItem("CAM-001", "L-0001",
                       ReturnRecord(Date(2026, 11, 8), ReturnCondition::MajorDamage, "Cracked lens"));

    EXPECT_EQ(statusOf("CAM-001"), EquipmentStatus::UnderMaintenance);
    EXPECT_THROW(lending.checkOut("CAM-001", "F-2001", Date(2026, 11, 8)), std::runtime_error);
    const std::vector<Loan> history = lending.getLoanHistory();
    ASSERT_TRUE(history[0].getReturnRecord().has_value());
    EXPECT_EQ(history[0].getReturnRecord()->getDamageDescription(), "Cracked lens");
}

TEST_F(LendingServiceTest, ReturnRejectsItemWithNoOpenLoan)
{
    const ReturnRecord goodReturn(Date(2026, 11, 8), ReturnCondition::Good);
    EXPECT_THROW(lending.returnItem("CAM-001", "L-0001", goodReturn), std::runtime_error);
    EXPECT_THROW(lending.returnItem("CAM-999", "L-0001", goodReturn), std::runtime_error);
}

TEST_F(LendingServiceTest, SecondReturnIsRejected)
{
    lending.checkOut("CAM-001", "S-1001", kNov2);
    lending.returnItem("CAM-001", "L-0001", ReturnRecord(Date(2026, 11, 8), ReturnCondition::Good));

    EXPECT_THROW(lending.returnItem("CAM-001", "L-0001", ReturnRecord(Date(2026, 11, 9), ReturnCondition::Good)),
                 std::runtime_error);
    const std::vector<Loan> history = lending.getLoanHistory();
    ASSERT_TRUE(history[0].getReturnRecord().has_value());
    EXPECT_EQ(history[0].getReturnRecord()->getReturnDate(), Date(2026, 11, 8));
}

TEST_F(LendingServiceTest, PriorLoanReturnCannotCloseNewLoanForSameAsset)
{
    const Loan first = lending.checkOut("CAM-001", "S-1001", kNov2);
    const ReturnRecord sameDayReturn(kNov2, ReturnCondition::Good);
    lending.returnItem("CAM-001", first.getLoanId(), sameDayReturn);
    const Loan second = lending.checkOut("CAM-001", "F-2001", kNov2);

    EXPECT_THROW(lending.returnItem("CAM-001", first.getLoanId(), sameDayReturn), std::runtime_error);
    EXPECT_THROW(lending.returnItem("CAM-002", second.getLoanId(), sameDayReturn), std::runtime_error);
    EXPECT_EQ(statusOf("CAM-001"), EquipmentStatus::OnLoan);
    const std::optional<Loan> active = lending.findActiveLoan("CAM-001");
    ASSERT_TRUE(active.has_value());
    EXPECT_EQ(active->getLoanId(), second.getLoanId());
    EXPECT_EQ(active->getBorrowerId(), "F-2001");

    const std::vector<Loan> history = lending.getLoanHistory();
    ASSERT_EQ(history.size(), 2u);
    EXPECT_TRUE(history[0].isClosed());
    EXPECT_FALSE(history[1].isClosed());
}

TEST_F(LendingServiceTest, RejectedReturnChangesNothing)
{
    lending.checkOut("CAM-001", "S-1001", kNov2);

    EXPECT_THROW(lending.returnItem("CAM-001", "L-0001", ReturnRecord(Date(2026, 11, 1), ReturnCondition::Good)),
                 std::runtime_error);
    EXPECT_EQ(statusOf("CAM-001"), EquipmentStatus::OnLoan);
    EXPECT_TRUE(lending.findActiveLoan("CAM-001").has_value());
}

// Data integrity (#6): returning closes a loan, and nothing is ever removed.
TEST_F(LendingServiceTest, HistoryKeepsEveryLoan)
{
    lending.checkOut("CAM-001", "S-1001", kNov2);
    lending.returnItem("CAM-001", "L-0001", ReturnRecord(Date(2026, 11, 8), ReturnCondition::Good));
    lending.checkOut("CAM-001", "F-2001", Date(2026, 11, 8));

    const std::vector<Loan> history = lending.getLoanHistory();
    ASSERT_EQ(history.size(), 2u);
    EXPECT_EQ(history[0].getLoanId(), "L-0001");
    EXPECT_TRUE(history[0].isClosed());
    EXPECT_EQ(history[1].getLoanId(), "L-0002");
    EXPECT_FALSE(history[1].isClosed());
}

TEST_F(LendingServiceTest, FindActiveLoanShowsBorrowerAndDueDate)
{
    EXPECT_FALSE(lending.findActiveLoan("CAM-001").has_value());
    lending.checkOut("CAM-001", "S-1001", kNov2);

    const std::optional<Loan> active = lending.findActiveLoan("CAM-001");
    ASSERT_TRUE(active.has_value());
    EXPECT_EQ(active->getBorrowerId(), "S-1001");
    EXPECT_EQ(active->getDueDate(), Date(2026, 11, 9));
}

// A loan returned late is not in the current overdue list.
TEST_F(LendingServiceTest, OverdueListHasOnlyOpenLoansPastTheirDueDate)
{
    lending.checkOut("CAM-001", "S-1001", kNov2);
    lending.checkOut("CAM-002", "F-2001", kNov2);
    lending.returnItem("CAM-002", "L-0002", ReturnRecord(Date(2026, 11, 12), ReturnCondition::Good));

    EXPECT_TRUE(lending.getOverdueLoans(Date(2026, 11, 9)).empty());
    const std::vector<Loan> overdue = lending.getOverdueLoans(Date(2026, 11, 12));
    ASSERT_EQ(overdue.size(), 1u);
    EXPECT_EQ(overdue[0].getAssetTag(), "CAM-001");
}

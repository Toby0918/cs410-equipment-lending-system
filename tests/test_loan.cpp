#include <gtest/gtest.h>

#include <stdexcept>

#include "Loan.h"

namespace
{

// Checked out Nov 2, due Nov 9.
Loan makeLoan()
{
    return Loan("L-0001", "CAM-001", "S-1001", Date(2026, 11, 2), Date(2026, 11, 9));
}

}

TEST(Loan, StoresDetailsAndStartsOpen)
{
    const Loan loan = makeLoan();
    EXPECT_EQ(loan.getLoanId(), "L-0001");
    EXPECT_EQ(loan.getAssetTag(), "CAM-001");
    EXPECT_EQ(loan.getBorrowerId(), "S-1001");
    EXPECT_EQ(loan.getCheckoutDate(), Date(2026, 11, 2));
    EXPECT_EQ(loan.getDueDate(), Date(2026, 11, 9));
    EXPECT_FALSE(loan.isClosed());
    EXPECT_FALSE(loan.getReturnRecord().has_value());
}

TEST(Loan, RejectsEmptyIds)
{
    const Date checkout(2026, 11, 2);
    const Date due(2026, 11, 9);
    EXPECT_THROW(Loan("", "CAM-001", "S-1001", checkout, due), std::runtime_error);
    EXPECT_THROW(Loan("L-0001", "", "S-1001", checkout, due), std::runtime_error);
    EXPECT_THROW(Loan("L-0001", "CAM-001", "", checkout, due), std::runtime_error);
}

// A same-day loan is allowed; a due date before checkout is not.
TEST(Loan, RejectsDueDateBeforeCheckout)
{
    const Date checkout(2026, 11, 2);
    EXPECT_THROW(Loan("L-0001", "CAM-001", "S-1001", checkout, Date(2026, 11, 1)), std::runtime_error);
    EXPECT_NO_THROW(Loan("L-0001", "CAM-001", "S-1001", checkout, checkout));
}

// Overdue starts the day after the due date, not on it.
TEST(Loan, OverdueOnlyAfterDueDate)
{
    const Loan loan = makeLoan();
    EXPECT_FALSE(loan.isOverdue(Date(2026, 11, 8)));
    EXPECT_FALSE(loan.isOverdue(Date(2026, 11, 9)));
    EXPECT_TRUE(loan.isOverdue(Date(2026, 11, 10)));
}

TEST(Loan, CloseLoanStoresReturnRecord)
{
    Loan loan = makeLoan();
    loan.closeLoan(ReturnRecord(Date(2026, 11, 8), ReturnCondition::Good));
    EXPECT_TRUE(loan.isClosed());
    ASSERT_TRUE(loan.getReturnRecord().has_value());
    EXPECT_EQ(loan.getReturnRecord()->getReturnDate(), Date(2026, 11, 8));
}

// A returned loan is never overdue, even if it came back late.
TEST(Loan, ClosedLoanIsNeverOverdue)
{
    Loan loan = makeLoan();
    loan.closeLoan(ReturnRecord(Date(2026, 11, 12), ReturnCondition::Good));
    EXPECT_FALSE(loan.isOverdue(Date(2026, 11, 20)));
}

TEST(Loan, CannotCloseTwice)
{
    Loan loan = makeLoan();
    loan.closeLoan(ReturnRecord(Date(2026, 11, 8), ReturnCondition::Good));
    EXPECT_THROW(loan.closeLoan(ReturnRecord(Date(2026, 11, 9), ReturnCondition::Good)), std::runtime_error);
}

TEST(Loan, RejectsReturnBeforeCheckout)
{
    Loan loan = makeLoan();
    EXPECT_THROW(loan.closeLoan(ReturnRecord(Date(2026, 11, 1), ReturnCondition::Good)), std::runtime_error);
    EXPECT_FALSE(loan.isClosed());
}

TEST(Loan, RejectsBlankIds)
{
    const Date checkout(2026, 11, 2);
    const Date due(2026, 11, 9);
    EXPECT_THROW(Loan(" \t", "CAM-001", "S-1001", checkout, due), std::runtime_error);
    EXPECT_THROW(Loan("L-0001", " \t\r\n", "S-1001", checkout, due), std::runtime_error);
    EXPECT_THROW(Loan("L-0001", "CAM-001", " \n", checkout, due), std::runtime_error);
}

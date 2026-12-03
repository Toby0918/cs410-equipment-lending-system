#include <gtest/gtest.h>

#include <stdexcept>

#include "Borrower.h"

// Registration fields (#11)
TEST(BorrowerTest, StoresRegistrationFields)
{
    Borrower borrower("U1001", "Ana Lee", "ana.lee@umb.edu", BorrowerType::Student);
    EXPECT_EQ(borrower.getBorrowerId(), "U1001");
    EXPECT_EQ(borrower.getName(), "Ana Lee");
    EXPECT_EQ(borrower.getEmail(), "ana.lee@umb.edu");
    EXPECT_EQ(borrower.getType(), BorrowerType::Student);
    EXPECT_EQ(borrower.getStatus(), BorrowerStatus::Active);
    EXPECT_FALSE(borrower.isFaculty());
}

TEST(BorrowerTest, RejectsMissingRequiredFields)
{
    EXPECT_THROW(Borrower("", "Ana Lee", "ana@umb.edu", BorrowerType::Student), std::runtime_error);
    EXPECT_THROW(Borrower("U1001", "   ", "ana@umb.edu", BorrowerType::Student), std::runtime_error);
    EXPECT_THROW(Borrower("U1001", "Ana Lee", "\t\n", BorrowerType::Student), std::runtime_error);
    EXPECT_THROW(Borrower("\v\f", "Ana Lee", "ana@umb.edu", BorrowerType::Student), std::runtime_error);
}

// Eligibility (#19)
TEST(BorrowerTest, ActiveBorrowerIsEligible)
{
    Borrower borrower("U1001", "Ana Lee", "ana@umb.edu", BorrowerType::Student);
    EXPECT_TRUE(borrower.isEligible());
    EXPECT_TRUE(borrower.canCheckOut(0, false));
    EXPECT_EQ(borrower.checkEligibility(0, false), BorrowerEligibility::Eligible);
}

TEST(BorrowerTest, SuspendedBorrowerIsNotEligible)
{
    Borrower borrower("U1001", "Ana Lee", "ana@umb.edu", BorrowerType::Student);
    borrower.setStatus(BorrowerStatus::Suspended);
    EXPECT_FALSE(borrower.isEligible());
    EXPECT_FALSE(borrower.canCheckOut(0, false));
    EXPECT_EQ(borrower.checkEligibility(0, false), BorrowerEligibility::Suspended);

    borrower.setStatus(BorrowerStatus::Active);
    EXPECT_TRUE(borrower.canCheckOut(0, false));
}

TEST(BorrowerTest, OverdueLoansBlockCheckout)
{
    Borrower borrower("U1001", "Ana Lee", "ana@umb.edu", BorrowerType::Student);
    EXPECT_FALSE(borrower.canCheckOut(0, true));
    EXPECT_EQ(borrower.checkEligibility(0, true), BorrowerEligibility::OverdueLoans);
}

TEST(BorrowerTest, StudentLoanLimit)
{
    Borrower student("U1001", "Ana Lee", "ana@umb.edu", BorrowerType::Student);
    EXPECT_EQ(student.getMaxActiveLoans(), kStudentMaxActiveLoans);
    EXPECT_TRUE(student.canBorrowMore(kStudentMaxActiveLoans - 1));
    EXPECT_FALSE(student.canBorrowMore(kStudentMaxActiveLoans));
    EXPECT_FALSE(student.canCheckOut(kStudentMaxActiveLoans, false));
    EXPECT_EQ(student.checkEligibility(kStudentMaxActiveLoans, false),
              BorrowerEligibility::LoanLimitReached);
}

TEST(BorrowerTest, FacultyLoanLimit)
{
    Borrower faculty("F2001", "Dr. Kim", "kim@umb.edu", BorrowerType::Faculty);
    EXPECT_TRUE(faculty.isFaculty());
    EXPECT_EQ(faculty.getMaxActiveLoans(), kFacultyMaxActiveLoans);
    EXPECT_TRUE(faculty.canBorrowMore(kFacultyMaxActiveLoans - 1));
    EXPECT_FALSE(faculty.canBorrowMore(kFacultyMaxActiveLoans));
}

TEST(BorrowerTest, NegativeActiveLoansThrows)
{
    Borrower borrower("U1001", "Ana Lee", "ana@umb.edu", BorrowerType::Student);
    EXPECT_THROW(borrower.canBorrowMore(-1), std::runtime_error);
}

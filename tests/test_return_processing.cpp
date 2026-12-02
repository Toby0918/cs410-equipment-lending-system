#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "Equipment.h"
#include "Loan.h"
#include "ReturnRecord.h"
#include "return_processing.h"

namespace
{

constexpr char kAssetTag[] = "CAM-001";
const Date kCheckoutDate(2026, 12, 1);
const Date kReturnDate(2026, 12, 2);

Loan makeLoan()
{
    return Loan("L-0001", kAssetTag, "S-1001", kCheckoutDate, Date(2026, 12, 8));
}

Equipment makeEquipment(
    const std::string& assetTag = kAssetTag,
    EquipmentStatus status = EquipmentStatus::OnLoan
)
{
    return Equipment(assetTag, "Digital Camera", "Camera", "EOS R50", "TEST-001", status);
}

}

TEST(ReturnProcessing, GoodReturnClosesLoanAndMakesItemAvailable)
{
    Loan loan = makeLoan();
    Equipment equipment = makeEquipment();

    processReturn(loan, equipment, ReturnRecord(kReturnDate, ReturnCondition::Good));

    EXPECT_EQ(equipment.getStatus(), EquipmentStatus::Available);
    ASSERT_TRUE(loan.isClosed());
    EXPECT_EQ(loan.getReturnRecord()->getReturnDate(), kReturnDate);
    EXPECT_EQ(loan.getReturnRecord()->getCondition(), ReturnCondition::Good);
    EXPECT_EQ(loan.getAssetTag(), equipment.getAssetTag());
}

TEST(ReturnProcessing, DamagedReturnsRecordConditionAndKeepItemUnavailable)
{
    const ReturnCondition conditions[] = {
        ReturnCondition::MinorDamage,
        ReturnCondition::MajorDamage,
        ReturnCondition::MissingParts
    };

    for (const ReturnCondition condition : conditions)
    {
        SCOPED_TRACE(static_cast<int>(condition));
        Loan loan = makeLoan();
        Equipment equipment = makeEquipment();

        processReturn(loan, equipment, ReturnRecord(kReturnDate, condition, "Needs inspection"));

        ASSERT_TRUE(loan.isClosed());
        EXPECT_EQ(loan.getReturnRecord()->getReturnDate(), kReturnDate);
        EXPECT_EQ(loan.getReturnRecord()->getCondition(), condition);
        EXPECT_EQ(loan.getReturnRecord()->getDamageDescription(), "Needs inspection");

        // The final mapping is pending. A damaged return must leave circulation.
        // 最终映射待确认。设备损坏归还后必须退出借用流转。
        EXPECT_TRUE(equipment.getStatus() == EquipmentStatus::UnderMaintenance
            || equipment.getStatus() == EquipmentStatus::Damaged);
        EXPECT_THROW(equipment.markCheckedOut(), std::runtime_error);
    }
}

TEST(ReturnProcessing, RepeatedReturnCannotAffectAnItemCheckedOutAgain)
{
    Loan loan = makeLoan();
    Equipment equipment = makeEquipment();
    processReturn(loan, equipment, ReturnRecord(kReturnDate, ReturnCondition::Good));
    equipment.markCheckedOut();
    const ReturnRecord secondReturn(Date(2026, 12, 3), ReturnCondition::MajorDamage, "Broken lens");

    EXPECT_THROW(processReturn(loan, equipment, secondReturn), std::runtime_error);

    EXPECT_EQ(equipment.getStatus(), EquipmentStatus::OnLoan);
    ASSERT_TRUE(loan.isClosed());
    EXPECT_EQ(loan.getReturnRecord()->getReturnDate(), kReturnDate);
    EXPECT_EQ(loan.getReturnRecord()->getCondition(), ReturnCondition::Good);
}

TEST(ReturnProcessing, RejectedEquipmentTransitionLeavesLoanOpen)
{
    Loan loan = makeLoan();
    Equipment equipment = makeEquipment(kAssetTag, EquipmentStatus::Available);
    const ReturnRecord record(kReturnDate, ReturnCondition::Good);

    EXPECT_THROW(processReturn(loan, equipment, record), std::runtime_error);

    EXPECT_FALSE(loan.isClosed());
    EXPECT_EQ(equipment.getStatus(), EquipmentStatus::Available);
}

TEST(ReturnProcessing, InvalidReturnDateLeavesItemOnLoanAndAllowsRetry)
{
    Loan loan = makeLoan();
    Equipment equipment = makeEquipment();
    const ReturnRecord earlyReturn(Date(2026, 11, 30), ReturnCondition::Good);

    EXPECT_THROW(processReturn(loan, equipment, earlyReturn), std::runtime_error);

    EXPECT_FALSE(loan.isClosed());
    EXPECT_EQ(equipment.getStatus(), EquipmentStatus::OnLoan);

    processReturn(loan, equipment, ReturnRecord(kReturnDate, ReturnCondition::Good));

    EXPECT_TRUE(loan.isClosed());
    EXPECT_EQ(equipment.getStatus(), EquipmentStatus::Available);
}

TEST(ReturnProcessing, RejectsAnAssetTagThatDoesNotMatchTheLoan)
{
    Loan loan = makeLoan();
    Equipment equipment = makeEquipment("CAM-002");
    const ReturnRecord record(kReturnDate, ReturnCondition::Good);

    EXPECT_THROW(processReturn(loan, equipment, record), std::runtime_error);

    EXPECT_FALSE(loan.isClosed());
    EXPECT_EQ(equipment.getStatus(), EquipmentStatus::OnLoan);
}

TEST(ReturnProcessing, BlankDamageDescriptionLeavesBothModelsUnchanged)
{
    Loan loan = makeLoan();
    Equipment equipment = makeEquipment();

    EXPECT_THROW(
        processReturn(loan, equipment, ReturnRecord(kReturnDate, ReturnCondition::MinorDamage, " \t")),
        std::runtime_error
    );

    EXPECT_FALSE(loan.isClosed());
    EXPECT_EQ(equipment.getStatus(), EquipmentStatus::OnLoan);
}

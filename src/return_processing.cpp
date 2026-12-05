#include "return_processing.h"

#include <stdexcept>
#include <type_traits>
#include <utility>

#include "Equipment.h"
#include "Loan.h"
#include "ReturnRecord.h"

void processReturn(Loan& loan, Equipment& equipment, const ReturnRecord& record)
{
    if (loan.getAssetTag() != equipment.getAssetTag())
    {
        throw std::runtime_error("The equipment asset tag does not match the loan");
    }

    // Stage the closure so a rejected equipment transition leaves the original loan open.
    // 先在副本上关闭借用记录。设备拒绝状态变更时，原借用记录仍保持开放。
    Loan updatedLoan = loan;
    updatedLoan.closeLoan(record);

    // The equipment validates before changing status. The final loan assignment cannot throw.
    // 设备先验证再改变状态。最后写回借用记录不会抛出异常。
    static_assert(std::is_nothrow_move_assignable_v<Loan>);
    equipment.markReturned(record.getCondition());
    loan = std::move(updatedLoan);
}

#pragma once

#include <optional>
#include <string>
#include <vector>

#include "Date.h"
#include "Loan.h"
#include "ReturnRecord.h"

class BorrowerRegistry;
class EquipmentInventory;

// Coordinate checkout and return and keep the session's loan history.
// 协调借出和归还，保留本次会话的借用历史。
class LendingService
{
public:
    // Use one service per session to share inventory, borrowers, and active loans.
    // 每次会话复用一个服务，共享库存、借用人和未归还的借用记录。
    LendingService(EquipmentInventory& inventory, BorrowerRegistry& borrowers);
    LendingService(const LendingService&) = delete;
    LendingService& operator=(const LendingService&) = delete;

    // Check eligibility and availability before recording a loan with the type's due date.
    // 先核对借用资格和设备可用性，再按设备类型计算到期日并登记借用。
    // A rejected checkout throws std::runtime_error and leaves inventory and history unchanged.
    // 借出被拒绝时抛出 std::runtime_error，并保持库存和历史记录原样。
    Loan checkOut(
        const std::string& assetTag,
        const std::string& borrowerId,
        const Date& today
    );

    // Close the open loan matching both identifiers and update the item in the same operation.
    // 同时匹配资产编号和借用编号，在同一次操作中关闭借用并更新设备。
    // A rejected return throws std::runtime_error and leaves both records unchanged.
    // 归还被拒绝时抛出 std::runtime_error，并保持两条记录原样。
    void returnItem(
        const std::string& assetTag,
        const std::string& loanId,
        const ReturnRecord& returnRecord
    );

    // Count the borrower's open loans for eligibility checks.
    // 统计该借用人未归还的借用，供资格核对使用。
    int countActiveLoans(const std::string& borrowerId) const;

    // Check whether the borrower has an open loan past its due date.
    // 核对该借用人是否有已超过到期日的未归还记录。
    bool hasOverdueLoans(const std::string& borrowerId, const Date& today) const;

    // Return the item's open loan for availability displays, if one exists.
    // 如有未归还的借用，返回该记录供可用性界面显示。
    std::optional<Loan> findActiveLoan(const std::string& assetTag) const;

    // List open loans past their due dates on the given day.
    // 按指定日期列出已逾期且尚未归还的借用。
    std::vector<Loan> getOverdueLoans(const Date& today) const;

    // Return both open and closed loans in checkout order for the session.
    // 按借出顺序返回本次会话中未归还及已归还的借用记录。
    std::vector<Loan> getLoanHistory() const;

private:
    const Loan* findOverdueLoan(const std::string& borrowerId, const Date& today) const;

    // Format the next session loan ID, such as "L-0001".
    // 格式化本次会话的下一个借用编号，例如 "L-0001"。
    std::string makeLoanId() const;

    EquipmentInventory& inventory_;
    BorrowerRegistry& borrowers_;
    std::vector<Loan> loans_;
    int nextLoanNumber_ = 1;
};

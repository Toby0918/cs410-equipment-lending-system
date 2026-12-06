#pragma once

#include <cstddef>
#include <map>
#include <string>

#include "Borrower.h"

// Store registered borrowers by university ID for the lending session.
// 在借还会话中按学校 ID 管理已注册的借用人。
class BorrowerRegistry
{
public:
    // Register an active account. A duplicate ID throws std::runtime_error.
    // 注册状态为有效的账户；学校 ID 重复时抛出 std::runtime_error。
    void registerBorrower(const Borrower& borrower);

    // Find the live borrower or return nullptr. Other registrations preserve the pointer.
    // 查找实际借用人记录；未注册时返回 nullptr。注册其他借用人后该指针仍有效。
    Borrower* findById(const std::string& borrowerId);

    // Look up a borrower for eligibility checks, or return nullptr if absent.
    // 只读查询借用人以核对资格；未注册时返回 nullptr。
    const Borrower* findById(const std::string& borrowerId) const;

    // Check whether a university ID is registered.
    // 核对学校 ID 是否已注册。
    bool contains(const std::string& borrowerId) const;

    // Count the borrowers registered in this session.
    // 统计本次会话中已注册的借用人。
    std::size_t size() const;

private:
    std::map<std::string, Borrower> borrowers_;
};

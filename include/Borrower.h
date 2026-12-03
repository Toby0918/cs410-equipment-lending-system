#pragma once

#include <string>

// Borrower category from issue #3. Faculty may borrow facultyOnly equipment types.
enum class BorrowerType
{
    Student,
    Faculty
};

// Account standing. Active alone does not make a borrower eligible (issue #3).
enum class BorrowerStatus
{
    Active,
    Suspended
};

// Decision for the lending service to turn into staff-facing feedback.
enum class BorrowerEligibility
{
    Eligible,
    Suspended,
    OverdueLoans,
    LoanLimitReached
};

// Maximum open loans per borrower type. Placeholder values until the team confirms limits.
constexpr int kStudentMaxActiveLoans = 3;
constexpr int kFacultyMaxActiveLoans = 5;

// One registered borrower and the eligibility rules checkout uses (issues #3, #11, #19).
class Borrower
{
public:
    // Throws std::runtime_error if the ID, name, or email is empty or only whitespace.
    Borrower(
        const std::string& borrowerId,
        const std::string& name,
        const std::string& email,
        BorrowerType type,
        BorrowerStatus status = BorrowerStatus::Active
    );

    // Registry entries can be copied, but their IDs must stay tied to the registry key.
    Borrower(const Borrower&) = default;
    Borrower& operator=(const Borrower&) = delete;

    // Return the university ID.
    const std::string& getBorrowerId() const;

    // Return the borrower's name.
    const std::string& getName() const;

    // Return the borrower's email.
    const std::string& getEmail() const;

    // Return Student or Faculty.
    BorrowerType getType() const;

    // Return the current account status.
    BorrowerStatus getStatus() const;

    // True for faculty borrowers, used for facultyOnly equipment types.
    bool isFaculty() const;

    // Suspend or reactivate the account.
    void setStatus(BorrowerStatus status);

    // Return the open-loan limit for this borrower's type.
    int getMaxActiveLoans() const;

    // Account standing only. Use checkEligibility or canCheckOut for a lending decision.
    bool isEligible() const;

    // True when activeLoans is below the limit. Throws std::runtime_error if activeLoans is negative.
    bool canBorrowMore(int activeLoans) const;

    // Evaluate current loan context and identify the reason to deny checkout.
    BorrowerEligibility checkEligibility(int activeLoans, bool hasOverdueLoans) const;

    // True when the full eligibility check allows checkout.
    bool canCheckOut(int activeLoans, bool hasOverdueLoans) const;

private:
    std::string borrowerId_;
    std::string name_;
    std::string email_;
    BorrowerType type_;
    BorrowerStatus status_;
};

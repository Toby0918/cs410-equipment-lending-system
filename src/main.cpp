#include "BorrowerRegistry.h"
#include "Date.h"
#include "Equipment.h"
#include "EquipmentInventory.h"
#include "LendingService.h"
#include "ReturnRecord.h"
#include "equipment_availability.h"
#include "name_search.h"

#include <array>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{

// Use readable labels for the lending status shown in search results.
// 为搜索结果中的设备借用状态提供易读的标签。
const char* statusLabel(EquipmentStatus status)
{
    switch (status)
    {
        case EquipmentStatus::Available:
            return "Available";
        case EquipmentStatus::OnLoan:
            return "On loan";
        case EquipmentStatus::UnderMaintenance:
            return "Under maintenance";
        case EquipmentStatus::Damaged:
            return "Damaged";
        case EquipmentStatus::Retired:
            return "Retired";
    }

    return "Unknown";
}

// Search the same inventory that checkout and availability use.
// 从借出和可用性查询使用的同一份库存中搜索设备。
void searchByName(const std::vector<Equipment>& inventory)
{
    std::cout << "Enter a name keyword (try CaMeRa): ";
    std::string keyword;
    if (!std::getline(std::cin, keyword))
    {
        return;
    }

    // Give blank input its own message before checking for matching names.
    // 在匹配名称前单独提示空白输入。
    if (keyword.find_first_not_of(" \t\r\n") == std::string::npos)
    {
        std::cout << "Please enter a nonblank keyword.\n";
        return;
    }

    std::size_t matches = 0;
    for (const Equipment& item : inventory)
    {
        if (matchesEquipmentName(item.getName(), keyword))
        {
            std::cout << item.getAssetTag() << " | " << item.getName()
                      << " | " << statusLabel(item.getStatus()) << '\n';
            ++matches;
        }
    }

    if (matches == 0)
    {
        std::cout << "No matching equipment found.\n";
    }
    else
    {
        std::cout << "Matches: " << matches << '\n';
    }
}

std::string formatDate(const Date& date)
{
    std::ostringstream dateText;
    dateText << std::setfill('0') << std::setw(4) << date.getYear() << '-'
             << std::setw(2) << date.getMonth() << '-' << std::setw(2) << date.getDay();
    return dateText.str();
}

// Show item status and open loans from the same records used for lending.
// 从实际借还记录显示设备状态与尚未归还的借用。
void viewAvailability(const std::vector<Equipment>& inventory, const LendingService& lending)
{
    constexpr std::array kStatuses
    {
        EquipmentStatus::Available,
        EquipmentStatus::OnLoan,
        EquipmentStatus::UnderMaintenance,
        EquipmentStatus::Damaged,
        EquipmentStatus::Retired
    };

    std::cout << "0. All statuses\n";
    for (std::size_t i = 0; i < kStatuses.size(); ++i)
    {
        std::cout << i + 1 << ". " << statusLabel(kStatuses[i]) << '\n';
    }
    std::cout << "Status (blank for all): ";

    std::string choice;
    if (!std::getline(std::cin, choice))
    {
        return;
    }

    std::optional<EquipmentStatus> status;
    if (!choice.empty() && choice != "0")
    {
        if (choice.size() != 1 || choice.front() < '1'
            || static_cast<std::size_t>(choice.front() - '1') >= kStatuses.size())
        {
            std::cout << "Invalid status selection.\n";
            return;
        }
        status = kStatuses[static_cast<std::size_t>(choice.front() - '1')];
    }

    std::cout << "Equipment type (blank for all, e.g. Camera): ";
    std::string category;
    if (!std::getline(std::cin, category))
    {
        return;
    }

    const auto matches = filterEquipmentAvailability(inventory, status, category);
    if (matches.empty())
    {
        std::cout << "No equipment matches the selected filters.\n";
        return;
    }

    for (const Equipment& item : matches)
    {
        std::cout << item.getAssetTag() << " | " << item.getName() << " | "
                  << item.getCategory() << " | " << statusLabel(item.getStatus());
        if (const auto loan = lending.findActiveLoan(item.getAssetTag()))
        {
            std::cout << " | Borrower " << loan->getBorrowerId()
                      << " | Due " << formatDate(loan->getDueDate())
                      << " | Loan " << loan->getLoanId();
        }
        std::cout << '\n';
    }
    std::cout << "Items: " << matches.size() << '\n';
}

bool readLine(const char* prompt, std::string& input)
{
    std::cout << prompt;
    return static_cast<bool>(std::getline(std::cin, input));
}

// Apply the same whitespace handling during registration and checkout.
// 注册与借出时采用相同的借用人 ID 空白处理规则。
bool readBorrowerId(const char* prompt, std::string& borrowerId)
{
    if (!readLine(prompt, borrowerId))
    {
        return false;
    }

    constexpr char whitespace[] = " \t\r\n\v\f";
    const auto first = borrowerId.find_first_not_of(whitespace);
    if (first == std::string::npos)
    {
        borrowerId.clear();
    }
    else
    {
        const auto last = borrowerId.find_last_not_of(whitespace);
        borrowerId = borrowerId.substr(first, last - first + 1);
    }
    return true;
}

// Register borrowers in the session registry so checkout can use them immediately.
// 在本次会话的名册中注册借用人，借出时可立即查到该记录。
void registerBorrower(BorrowerRegistry& registry)
{
    std::string borrowerId;
    std::string name;
    std::string email;
    std::string typeChoice;
    if (!readBorrowerId("University ID: ", borrowerId)
        || !readLine("Name: ", name)
        || !readLine("Email: ", email)
        || !readLine("Borrower type (1. Student, 2. Faculty): ", typeChoice))
    {
        return;
    }
    if (typeChoice != "1" && typeChoice != "2")
    {
        std::cout << "Choose 1 for Student or 2 for Faculty.\n";
        return;
    }

    const BorrowerType type = typeChoice == "1" ? BorrowerType::Student : BorrowerType::Faculty;
    try
    {
        registry.registerBorrower(Borrower(borrowerId, name, email, type));
        std::cout << "Registered borrower " << borrowerId << ".\n";
    }
    catch (const std::runtime_error& error)
    {
        std::cout << error.what() << '\n';
    }
}

Date parseDate(const std::string& text)
{
    int year, month, day;
    char firstDash, secondDash;
    std::istringstream input(text);
    if (!(input >> year >> firstDash >> month >> secondDash >> day)
        || firstDash != '-' || secondDash != '-' || !(input >> std::ws).eof())
    {
        throw std::runtime_error("Enter a valid date in YYYY-MM-DD format.");
    }
    return Date(year, month, day);
}

void checkOut(LendingService& lending)
{
    std::string assetTag, borrowerId, date;
    if (!readLine("Asset tag: ", assetTag)
        || !readBorrowerId("Borrower ID: ", borrowerId)
        || !readLine("Checkout date (YYYY-MM-DD): ", date))
    {
        return;
    }

    const Loan loan = lending.checkOut(assetTag, borrowerId, parseDate(date));
    std::cout << "Checked out " << assetTag << " as " << loan.getLoanId()
              << ". Due " << formatDate(loan.getDueDate()) << ".\n";
}

void returnEquipment(LendingService& lending)
{
    constexpr std::array kConditions
    {
        ReturnCondition::Good,
        ReturnCondition::MinorDamage,
        ReturnCondition::MajorDamage,
        ReturnCondition::MissingParts
    };
    std::string assetTag, loanId, date, choice;
    if (!readLine("Asset tag: ", assetTag)
        || !readLine("Loan ID: ", loanId)
        || !readLine("Return date (YYYY-MM-DD): ", date)
        || !readLine("Condition (1. Good, 2. Minor damage, 3. Major damage, 4. Missing parts): ", choice))
    {
        return;
    }
    if (choice.size() != 1 || choice.front() < '1' || choice.front() > '4')
    {
        throw std::runtime_error("Choose a return condition from 1 to 4.");
    }
    const auto condition = kConditions[static_cast<std::size_t>(choice.front() - '1')];
    std::string description;
    if (condition != ReturnCondition::Good && !readLine("Damage description: ", description))
    {
        return;
    }

    lending.returnItem(assetTag, loanId, ReturnRecord(parseDate(date), condition, description));
    std::cout << "Returned " << assetTag << ".\n";
}

void viewOverdueLoans(const LendingService& lending)
{
    std::string date;
    if (!readLine("As of date (YYYY-MM-DD): ", date))
    {
        return;
    }

    const auto overdue = lending.getOverdueLoans(parseDate(date));
    if (overdue.empty())
    {
        std::cout << "No overdue loans.\n";
        return;
    }
    for (const Loan& loan : overdue)
    {
        std::cout << loan.getLoanId() << " | " << loan.getAssetTag() << " | "
                  << loan.getBorrowerId() << " | Due " << formatDate(loan.getDueDate()) << '\n';
    }
}

}

int main()
{
    // Seed the inventory so each demo starts with the same four items.
    // 用这四条设备记录初始化库存，确保每次演示都从相同数据开始。
    const std::vector<Equipment> sampleItems
    {
        {"CAM-001", "Digital Camera", "Camera", "EOS R50", "DEMO-001"},
        {"CAM-002", "Action Camera", "Camera", "HERO12", "DEMO-002"},
        {"AUD-001", "USB Microphone", "Audio", "Yeti", "DEMO-003"},
        {"ACC-001", "Tripod", "Accessory", "Compact", "DEMO-004"}
    };

    // Use sample loan periods until the team confirms the production policy.
    // 团队确认正式借用规则前，演示继续使用样例借期。
    EquipmentInventory inventory;
    inventory.addType({"Camera", 7});
    inventory.addType({"Audio", 7});
    inventory.addType({"Accessory", 7});
    for (const Equipment& item : sampleItems)
    {
        inventory.add(item);
    }
    BorrowerRegistry borrowers;
    LendingService lending(inventory, borrowers);

    std::cout << "University Equipment Lending System\n"
              << "Sample inventory\n"
              << "Rehearsal loan period: 7 days\n";

    std::string choice;
    while (true)
    {
        std::cout << "\n1. Search equipment by name\n"
                  << "2. View equipment availability\n"
                  << "3. Register borrower\n"
                  << "4. Check out equipment\n"
                  << "5. Return equipment\n"
                  << "6. View overdue loans\n"
                  << "0. Exit\n"
                  << "> ";

        if (!std::getline(std::cin, choice) || choice == "0")
        {
            return 0;
        }
        if (choice == "1")
        {
            searchByName(inventory.listItems());
        }
        else if (choice == "2")
        {
            viewAvailability(inventory.listItems(), lending);
        }
        else if (choice == "3")
        {
            registerBorrower(borrowers);
        }
        else
        {
            try
            {
                if (choice == "4")
                {
                    checkOut(lending);
                }
                else if (choice == "5")
                {
                    returnEquipment(lending);
                }
                else if (choice == "6")
                {
                    viewOverdueLoans(lending);
                }
                else
                {
                    std::cout << "Choose an option from 0 to 6.\n";
                }
            }
            catch (const std::runtime_error& error)
            {
                std::cout << error.what() << '\n';
            }
        }
    }
}

#include "BorrowerRegistry.h"
#include "Equipment.h"
#include "equipment_availability.h"
#include "name_search.h"

#include <array>
#include <cstddef>
#include <iostream>
#include <optional>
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

// Run one name search and print matching equipment from the sample inventory.
// 执行一次名称搜索，显示示例库存中的匹配设备。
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

// List the sample inventory using the staff member's status and type filters.
// 按管理人员选择的状态和设备类型列出样例库存。
void viewAvailability(const std::vector<Equipment>& inventory)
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
                  << item.getCategory() << " | " << statusLabel(item.getStatus()) << '\n';
    }
    std::cout << "Items: " << matches.size() << '\n';
}

bool readLine(const char* prompt, std::string& input)
{
    std::cout << prompt;
    return static_cast<bool>(std::getline(std::cin, input));
}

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

// Use the same registry for each registration during this CLI session.
void registerBorrower(BorrowerRegistry& registry)
{
    std::string borrowerId;
    std::string name;
    std::string email;
    std::string typeChoice;
    if (!readBorrowerId("University ID: ", borrowerId) || !readLine("Name: ", name)
        || !readLine("Email: ", email) || !readLine("Borrower type (1. Student, 2. Faculty): ", typeChoice))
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

}

int main()
{
    // These four demo records are the inventory for the Milestone 3 search.
    // M3 搜索使用这四条演示记录作为库存。
    const std::vector<Equipment> inventory
    {
        {"CAM-001", "Digital Camera", "Camera", "EOS R50", "DEMO-001"},
        {"CAM-002", "Action Camera", "Camera", "HERO12", "DEMO-002"},
        {"AUD-001", "USB Microphone", "Audio", "Yeti", "DEMO-003"},
        {"ACC-001", "Tripod", "Accessory", "Compact", "DEMO-004"}
    };
    BorrowerRegistry borrowers;

    std::cout << "University Equipment Lending System\n"
              << "Sample inventory\n";

    std::string choice;
    while (true)
    {
        std::cout << "\n1. Search equipment by name\n"
                  << "2. View equipment availability\n"
                  << "3. Register borrower\n"
                  << "0. Exit\n"
                  << "> ";

        if (!std::getline(std::cin, choice) || choice == "0")
        {
            return 0;
        }
        if (choice == "1")
        {
            searchByName(inventory);
        }
        else if (choice == "2")
        {
            viewAvailability(inventory);
        }
        else if (choice == "3")
        {
            registerBorrower(borrowers);
        }
        else
        {
            std::cout << "Choose 1, 2, 3, or 0.\n";
        }
    }
}

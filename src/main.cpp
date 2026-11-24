#include "Equipment.h"
#include "name_search.h"

#include <cstddef>
#include <iostream>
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

    std::cout << "University Equipment Lending System\n"
              << "Sample inventory\n";

    std::string choice;
    while (true)
    {
        std::cout << "\n1. Search equipment by name\n"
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
        else
        {
            std::cout << "Choose 1 or 0.\n";
        }
    }
}

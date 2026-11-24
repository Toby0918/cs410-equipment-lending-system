#include "Equipment.h"
#include "name_search.h"

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

namespace
{
const char* statusLabel(EquipmentStatus status)
{
    switch (status)
    {
        case EquipmentStatus::Available: return "Available";
        case EquipmentStatus::OnLoan: return "On loan";
        case EquipmentStatus::UnderMaintenance: return "Under maintenance";
        case EquipmentStatus::Damaged: return "Damaged";
        case EquipmentStatus::Retired: return "Retired";
    }

    return "Unknown";
}

void searchByName(const std::vector<Equipment>& inventory)
{
    std::cout << "Enter a name keyword (try CaMeRa): ";
    std::string keyword;
    if (!std::getline(std::cin, keyword))
    {
        return;
    }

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

} // namespace

int main()
{
    const std::vector<Equipment> inventory{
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

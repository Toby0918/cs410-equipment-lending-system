#include "Equipment.h"
#include "name_search.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <stdexcept>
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

void showItem(const Equipment& item)
{
    std::cout << item.getAssetTag() << " | " << item.getName()
              << " | " << statusLabel(item.getStatus()) << '\n';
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

    int matches = 0;
    for (const Equipment& item : inventory)
    {
        if (matchesEquipmentName(item.getName(), keyword))
        {
            showItem(item);
            ++matches;
        }
    }

    if (matches == 0)
    {
        std::cout << "No matching equipment.\n";
    }
    else
    {
        std::cout << "Matches: " << matches << '\n';
    }
}

Equipment* selectEquipment(std::vector<Equipment>& inventory)
{
    std::cout << "Enter an asset tag (try CAM-001): ";
    std::string assetTag;
    if (!std::getline(std::cin, assetTag))
    {
        return nullptr;
    }

    const auto item = std::find_if(
        inventory.begin(), inventory.end(),
        [&assetTag](const Equipment& equipment)
        {
            return equipment.getAssetTag() == assetTag;
        });
    if (item == inventory.end())
    {
        std::cout << "Equipment not found.\n";
        return nullptr;
    }

    return &*item;
}

void checkoutEquipment(std::vector<Equipment>& inventory)
{
    Equipment* item = selectEquipment(inventory);
    if (item == nullptr)
    {
        return;
    }

    try
    {
        item->markCheckedOut();
        std::cout << "Checked out: ";
        showItem(*item);
    }
    catch (const std::runtime_error& error)
    {
        std::cout << "Checkout blocked: " << error.what() << '\n';
    }
}

void returnEquipment(std::vector<Equipment>& inventory)
{
    Equipment* item = selectEquipment(inventory);
    if (item == nullptr)
    {
        return;
    }

    constexpr std::array<ReturnCondition, 4> returnConditions{
        ReturnCondition::Good, ReturnCondition::MinorDamage,
        ReturnCondition::MajorDamage, ReturnCondition::MissingParts
    };
    std::cout << "Return condition (1 = Good, 2 = Minor damage, "
              << "3 = Major damage, 4 = Missing parts): ";
    std::string condition;
    if (!std::getline(std::cin, condition))
    {
        return;
    }
    if (condition.size() != 1 || condition[0] < '1' || condition[0] > '4')
    {
        std::cout << "Choose 1, 2, 3, or 4 for the return condition.\n";
        return;
    }

    const auto conditionIndex = static_cast<std::size_t>(condition[0] - '1');
    try
    {
        item->markReturned(returnConditions[conditionIndex]);
        std::cout << "Returned: ";
        showItem(*item);
    }
    catch (const std::runtime_error& error)
    {
        std::cout << "Return blocked: " << error.what() << '\n';
    }
}

void viewEquipmentDetails(std::vector<Equipment>& inventory)
{
    const Equipment* item = selectEquipment(inventory);
    if (item == nullptr)
    {
        return;
    }

    showItem(*item);
    std::cout << "Category: " << item->getCategory() << '\n'
              << "Model: " << item->getModel() << '\n'
              << "Serial number: " << item->getSerialNumber() << '\n';
}

void markEquipmentDamaged(std::vector<Equipment>& inventory)
{
    Equipment* item = selectEquipment(inventory);
    if (item == nullptr)
    {
        return;
    }

    try
    {
        item->markDamaged();
        std::cout << "Marked damaged: ";
        showItem(*item);
    }
    catch (const std::runtime_error& error)
    {
        std::cout << "Damage status blocked: " << error.what() << '\n';
    }
}

} // namespace

int main()
{
    std::vector<Equipment> inventory{
        {"CAM-001", "Digital Camera", "Camera", "EOS R50", "DEMO-001"},
        {"CAM-002", "Action Camera", "Camera", "HERO12", "DEMO-002"},
        {"AUD-001", "USB Microphone", "Audio", "Yeti", "DEMO-003"},
        {"ACC-001", "Tripod", "Accessory", "Compact", "DEMO-004"}
    };

    std::cout << "University Equipment Lending System\n"
              << "Project 5 | Team classroom demo | Sample inventory\n";

    std::string choice;
    while (true)
    {
        std::cout << "\n1. Search equipment by name\n"
                  << "2. Check out equipment\n"
                  << "3. Return equipment\n"
                  << "4. View equipment details\n"
                  << "5. Mark equipment as damaged\n"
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
            checkoutEquipment(inventory);
        }
        else if (choice == "3")
        {
            returnEquipment(inventory);
        }
        else if (choice == "4")
        {
            viewEquipmentDetails(inventory);
        }
        else if (choice == "5")
        {
            markEquipmentDamaged(inventory);
        }
        else
        {
            std::cout << "Choose 1, 2, 3, 4, 5, or 0.\n";
        }
    }
}

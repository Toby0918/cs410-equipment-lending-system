#include "equipment_availability.h"

std::vector<Equipment> filterEquipmentAvailability(
    const std::vector<Equipment>& inventory,
    std::optional<EquipmentStatus> status,
    std::string_view category
)
{
    std::vector<Equipment> matches;
    for (const Equipment& item : inventory)
    {
        if (status && item.getStatus() != *status)
        {
            continue;
        }
        if (!category.empty() && item.getCategory() != category)
        {
            continue;
        }

        matches.push_back(item);
    }
    return matches;
}

#include "EquipmentInventory.h"

#include <stdexcept>

void EquipmentInventory::addType(const EquipmentType& type)
{
    const std::string& typeName = type.getTypeName();
    if (!types_.try_emplace(typeName, type).second)
    {
        throw std::runtime_error("The type " + typeName + " is already in the catalog");
    }
}

void EquipmentInventory::add(const Equipment& equipment)
{
    const std::string assetTag = equipment.getAssetTag();
    if (getType(equipment.getCategory()) == nullptr)
    {
        throw std::runtime_error("The category " + equipment.getCategory() + " is not in the catalog");
    }
    if (equipment.getSerialNumber().find_first_not_of(" \t\r\n\v\f") == std::string::npos)
    {
        throw std::runtime_error("New equipment needs a serial number");
    }
    if (!equipment.isAvailable())
    {
        throw std::runtime_error("New equipment must be Available");
    }

    // Keep the original record when the same asset tag is submitted again.
    // 重复登记同一个资产编号时，保留原有设备记录。
    if (!items_.try_emplace(assetTag, equipment).second)
    {
        throw std::runtime_error("Asset tag " + assetTag + " is already in the inventory");
    }
}

Equipment* EquipmentInventory::findByAssetTag(const std::string& assetTag)
{
    auto it = items_.find(assetTag);
    if (it == items_.end())
    {
        return nullptr;
    }
    return &it->second;
}

const Equipment* EquipmentInventory::findByAssetTag(const std::string& assetTag) const
{
    auto it = items_.find(assetTag);
    if (it == items_.end())
    {
        return nullptr;
    }
    return &it->second;
}

const EquipmentType* EquipmentInventory::getType(const std::string& category) const
{
    auto it = types_.find(category);
    if (it == types_.end())
    {
        return nullptr;
    }
    return &it->second;
}

std::vector<Equipment> EquipmentInventory::listItems() const
{
    std::vector<Equipment> items;
    items.reserve(items_.size());
    for (const auto& entry : items_)
    {
        items.push_back(entry.second);
    }
    return items;
}

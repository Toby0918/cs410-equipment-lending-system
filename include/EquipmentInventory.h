#pragma once

#include <map>
#include <string>
#include <vector>

#include "Equipment.h"
#include "EquipmentType.h"

// Owns every item and the catalog of equipment types (issue #2).
class EquipmentInventory
{
public:
    // Adds a type to the catalog. Throws std::runtime_error if a type with the
    // same name is already in the catalog.
    void addType(const EquipmentType& type);

    // Adds a new item. Throws std::runtime_error if the asset tag is already
    // used, the item's category isn't in the catalog, its serial number is
    // blank, or the item isn't Available. Nothing is added when it throws.
    void add(const Equipment& equipment);

    // The live item, or nullptr if no item has this asset tag.
    // The pointer stays valid when more items are added.
    Equipment* findByAssetTag(const std::string& assetTag);

    // Read-only lookup. Returns nullptr if no item has this asset tag.
    const Equipment* findByAssetTag(const std::string& assetTag) const;

    // The type for an item's category, or nullptr if it isn't in the catalog.
    const EquipmentType* getType(const std::string& category) const;

    // Returns a snapshot of the live inventory for search and display.
    std::vector<Equipment> listItems() const;

private:
    std::map<std::string, Equipment> items_;
    std::map<std::string, EquipmentType> types_;
};

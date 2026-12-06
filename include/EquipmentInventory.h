#pragma once

#include <map>
#include <string>
#include <vector>

#include "Equipment.h"
#include "EquipmentType.h"

// Own the equipment records and their type catalog for the session.
// 管理本次会话中的设备记录和设备类型目录。
class EquipmentInventory
{
public:
    // Add a type to the catalog. A duplicate type name throws std::runtime_error.
    // 登记设备类型；类型名称重复时抛出 std::runtime_error。
    void addType(const EquipmentType& type);

    // Add an available item with a unique asset tag, catalog category, and nonblank serial number.
    // 登记可借设备，要求资产编号唯一、类别已登记且序列号非空白。
    // Rejected items throw std::runtime_error before the inventory is changed.
    // 登记被拒绝时抛出 std::runtime_error，库存保持原样。
    void add(const Equipment& equipment);

    // Find the live item or return nullptr. Adding other items preserves the pointer.
    // 查找实际库存记录；找不到时返回 nullptr。登记其他设备后该指针仍有效。
    Equipment* findByAssetTag(const std::string& assetTag);

    // Look up an asset tag without exposing a mutable item, or return nullptr.
    // 按资产编号只读查找设备；找不到时返回 nullptr。
    const Equipment* findByAssetTag(const std::string& assetTag) const;

    // Look up the lending policy for a category, or return nullptr.
    // 查询设备类别的借用规则；找不到时返回 nullptr。
    const EquipmentType* getType(const std::string& category) const;

    // Return a snapshot so search and display can read the inventory without mutating it.
    // 返回库存快照，供搜索和展示读取。
    std::vector<Equipment> listItems() const;

private:
    std::map<std::string, Equipment> items_;
    std::map<std::string, EquipmentType> types_;
};

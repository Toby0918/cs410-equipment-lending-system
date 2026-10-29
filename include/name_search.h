#pragma once

#include <string>

// Check whether an equipment name matches the search keyword.
// 检查设备名称是否匹配搜索关键词。
bool matchesEquipmentName(
    const std::string& equipmentName,
    const std::string& keyword
);
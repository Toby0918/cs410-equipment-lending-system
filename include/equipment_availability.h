#pragma once

#include <optional>
#include <string_view>
#include <vector>

#include "Equipment.h"

// Return entries matching the optional status and exact category. An empty category selects all types.
// 按可选状态和精确类别筛选设备。类别留空时包含所有设备类型。
std::vector<Equipment> filterEquipmentAvailability(
    const std::vector<Equipment>& inventory,
    std::optional<EquipmentStatus> status,
    std::string_view category
);

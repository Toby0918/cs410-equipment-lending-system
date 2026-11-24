#pragma once

#include <string>

// Lending state of one physical item.
enum class EquipmentStatus
{
    Available,
    OnLoan,
    UnderMaintenance,
    Damaged,
    Retired
};

// Condition reported when an item comes back.
enum class ReturnCondition
{
    Good,
    MinorDamage,
    MajorDamage,
    MissingParts
};

// One physical item. The asset tag is the university identifier.
class Equipment
{
public:
    // Rejects an asset tag or name that is empty or only spaces, tabs, or newlines.
    Equipment(
        const std::string& assetTag,
        const std::string& name,
        const std::string& category,
        const std::string& model,
        const std::string& serialNumber,
        EquipmentStatus status = EquipmentStatus::Available);

    std::string getAssetTag() const;
    std::string getName() const;
    std::string getModel() const;
    std::string getCategory() const;
    std::string getSerialNumber() const;
    EquipmentStatus getStatus() const;

    bool isAvailable() const;

    // Available becomes OnLoan. Any other status is rejected.
    void markCheckedOut();

    // OnLoan becomes Available or UnderMaintenance. Any other status is rejected.
    void markReturned(ReturnCondition condition);

    // UnderMaintenance becomes Damaged. Other states are rejected.
    void markDamaged();

private:
    std::string assetTag_;
    std::string name_;
    std::string category_;
    std::string model_;
    std::string serialNumber_;
    EquipmentStatus status_;
};

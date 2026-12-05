#pragma once

#include <string>

// Lending state of one physical item.
// 单件设备的借用状态。
enum class EquipmentStatus
{
    Available,
    OnLoan,
    UnderMaintenance,
    Damaged,
    Retired
};

// Condition reported when an item comes back.
// 设备归还时登记的状况。
enum class ReturnCondition
{
    Good,
    MinorDamage,
    MajorDamage,
    MissingParts
};

// One physical item identified by its university asset tag.
// 单件实体设备，以学校资产编号标识。
class Equipment
{
public:
    // Reject an empty asset tag or name, including values made only of spaces, tabs, or line breaks.
    // 拒绝空的资产编号或设备名称，也拒绝只包含空格、制表符或换行符的值。
    Equipment(
        const std::string& assetTag,
        const std::string& name,
        const std::string& category,
        const std::string& model,
        const std::string& serialNumber,
        EquipmentStatus status = EquipmentStatus::Available
    );

    // Keep the item's identity stable when accessed through the inventory.
    Equipment(const Equipment&) = default;
    Equipment& operator=(const Equipment&) = delete;

    // Return the university asset tag.
    // 返回学校资产编号。
    std::string getAssetTag() const;

    // Return the equipment name as stored.
    // 返回按原样保存的设备名称。
    std::string getName() const;

    // Return the equipment model.
    // 返回设备型号。
    std::string getModel() const;

    // Return the equipment category.
    // 返回设备类别。
    std::string getCategory() const;

    // Return the equipment serial number.
    // 返回设备序列号。
    std::string getSerialNumber() const;

    // Return the current lending status.
    // 返回当前借用状态。
    EquipmentStatus getStatus() const;

    // Check whether the item is available for checkout.
    // 检查设备当前是否可借。
    bool isAvailable() const;

    // Move an available item to OnLoan. Reject checkout from any other status.
    // 将可借设备设为借出中，拒绝从其他状态借出。
    void markCheckedOut();

    // Accept returns only for items on loan. Good returns become available and other returns go to maintenance.
    // 只接受归还已借出的设备。状况良好的设备恢复可借，其余转入维护。
    void markReturned(ReturnCondition condition);

    // Mark an item as damaged only while it is under maintenance.
    // 只有维护中的设备才能标记为损坏。
    void markDamaged();

private:
    std::string assetTag_;
    std::string name_;
    std::string category_;
    std::string model_;
    std::string serialNumber_;
    EquipmentStatus status_;
};

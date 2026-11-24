#include "Equipment.h"

#include <stdexcept>

namespace
{

// Ordinary whitespace only. Unicode spaces are still an open team question.
bool isBlank(const std::string& text)
{
    for (unsigned char character : text)
    {
        if (character != ' ' && character != '\t' && character != '\n' && character != '\r')
        {
            return false;
        }
    }

    return true;
}

} // namespace

Equipment::Equipment(
    const std::string& assetTag,
    const std::string& name,
    const std::string& category,
    const std::string& model,
    const std::string& serialNumber,
    EquipmentStatus status)
    : assetTag_(assetTag)
    , name_(name)
    , category_(category)
    , model_(model)
    , serialNumber_(serialNumber)
    , status_(status)
{
    // Week 4 and Week 5 substitute a safe default for an invalid number.
    // An asset tag has no safe substitute, and the team convention reports
    // the failure with std::runtime_error.
    if (isBlank(assetTag_))
    {
        throw std::runtime_error("asset tag is required");
    }

    if (isBlank(name_))
    {
        throw std::runtime_error("equipment name is required");
    }
}

std::string Equipment::getAssetTag() const
{
    return assetTag_;
}

std::string Equipment::getName() const
{
    return name_;
}

std::string Equipment::getModel() const
{
    return model_;
}

std::string Equipment::getCategory() const
{
    return category_;
}

std::string Equipment::getSerialNumber() const
{
    return serialNumber_;
}

EquipmentStatus Equipment::getStatus() const
{
    return status_;
}

bool Equipment::isAvailable() const
{
    return status_ == EquipmentStatus::Available;
}

void Equipment::markCheckedOut()
{
    if (status_ != EquipmentStatus::Available)
    {
        throw std::runtime_error("only available equipment can be checked out");
    }

    status_ = EquipmentStatus::OnLoan;
}

void Equipment::markReturned(ReturnCondition condition)
{
    if (status_ != EquipmentStatus::OnLoan)
    {
        throw std::runtime_error("only loaned equipment can be returned");
    }

    if (condition == ReturnCondition::Good)
    {
        status_ = EquipmentStatus::Available;
        return;
    }

    status_ = EquipmentStatus::UnderMaintenance;
}

void Equipment::markDamaged()
{
    if (status_ != EquipmentStatus::UnderMaintenance)
    {
        throw std::runtime_error("only equipment under maintenance can be marked damaged");
    }

    status_ = EquipmentStatus::Damaged;
}

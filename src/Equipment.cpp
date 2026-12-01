#include "Equipment.h"

#include <stdexcept>

namespace
{

// Treat only ordinary spaces, tabs, carriage returns, and line feeds as blank. Unicode whitespace is an open team question.
// 空白只包括普通空格、制表符、回车符和换行符。是否支持 Unicode 空白字符仍待团队讨论。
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

}

Equipment::Equipment(
    const std::string& assetTag,
    const std::string& name,
    const std::string& category,
    const std::string& model,
    const std::string& serialNumber,
    EquipmentStatus status
)
    : assetTag_(assetTag),
      name_(name),
      category_(category),
      model_(model),
      serialNumber_(serialNumber),
      status_(status)
{
    // Weeks 4 and 5 use a safe default for invalid numbers. An asset tag has no safe default, so report invalid input with std::runtime_error.
    // 第 4 周和第 5 周的练习会为无效数字使用安全默认值。资产编号没有安全默认值，因此用 std::runtime_error 报告无效输入。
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

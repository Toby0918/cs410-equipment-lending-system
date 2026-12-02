#pragma once

class Equipment;
class Loan;
class ReturnRecord;

// Record a return for the loan's equipment. A rejected return leaves both unchanged.
// 为借用记录对应的设备登记归还。归还被拒绝时，两者的状态均保持不变。
void processReturn(Loan& loan, Equipment& equipment, const ReturnRecord& record);

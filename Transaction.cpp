#include "Transaction.h"
#include <sstream>
#include <iomanip>

// 无参构造函数
Transaction::Transaction() : id(0), isIncome(false), category(""), 
                               date(""), remark(""), amount(0) {}

// 带参构造函数
Transaction::Transaction(int id, bool isIncome, const std::string& category, 
                          const std::string& date, const std::string& remark, long long amount)
    : id(id), isIncome(isIncome), category(category), date(date), remark(remark), amount(amount) {}

// Getter 方法实现
int Transaction::getId() const { return id; }
bool Transaction::getIsIncome() const { return isIncome; }
std::string Transaction::getCategory() const { return category; }
std::string Transaction::getDate() const { return date; }
std::string Transaction::getRemark() const { return remark; }
long long Transaction::getAmount() const { return amount; }

// Setter 方法实现
void Transaction::setId(int id) { this->id = id; }
void Transaction::setIsIncome(bool isIncome) { this->isIncome = isIncome; }
void Transaction::setCategory(const std::string& category) { this->category = category; }
void Transaction::setDate(const std::string& date) { this->date = date; }
void Transaction::setRemark(const std::string& remark) { this->remark = remark; }
void Transaction::setAmount(long long amount) { this->amount = amount; }

// 转换金额为字符串 (标准货币单位)
std::string Transaction::getAmountString() const {
    std::stringstream ss;
    long long integerPart = amount / 100;
    long long decimalPart = amount % 100;
    
    ss << integerPart << "." << std::setw(2) << std::setfill('0') << decimalPart;
    return ss.str();
}
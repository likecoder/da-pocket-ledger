#include "Transaction.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>

// 构造函数
Transaction::Transaction(int id, bool isIncome, const std::string& category, 
                        const std::string& date, const std::string& note, long amount)
    : id(id), isIncome(isIncome), category(category), date(date), note(note), amount(amount) {
}

// 默认构造函数
Transaction::Transaction() : id(0), isIncome(true), category(""), date(""), note(""), amount(0) {
}

// 获取器方法
int Transaction::getId() const {
    return id;
}

bool Transaction::getIsIncome() const {
    return isIncome;
}

std::string Transaction::getCategory() const {
    return category;
}

std::string Transaction::getDate() const {
    return date;
}

std::string Transaction::getNote() const {
    return note;
}

long Transaction::getAmount() const {
    return amount;
}

// 设置器方法
void Transaction::setId(int id) {
    this->id = id;
}

void Transaction::setIsIncome(bool isIncome) {
    this->isIncome = isIncome;
}

void Transaction::setCategory(const std::string& category) {
    this->category = category;
}

void Transaction::setDate(const std::string& date) {
    this->date = date;
}

void Transaction::setNote(const std::string& note) {
    this->note = note;
}

void Transaction::setAmount(long amount) {
    this->amount = amount;
}

// 将金额从分转换为元（用于显示）
double Transaction::getAmountInYuan() const {
    return static_cast<double>(amount) / 100.0;
}

// 将元转换为分（用于存储）
long Transaction::yuanToFen(double yuan) {
    return static_cast<long>(yuan * 100 + 0.5); // 四舍五入
}

// 格式化输出交易信息
std::string Transaction::toString() const {
    std::ostringstream oss;
    oss << id << "|" << (isIncome ? "1" : "0") << "|" << category << "|" 
        << date << "|" << note << "|" << amount;
    return oss.str();
}

// 从字符串解析交易信息（用于文件读取）
Transaction Transaction::fromString(const std::string& str) {
    std::istringstream iss(str);
    std::string token;
    Transaction trans;
    
    try {
        // 解析ID
        if (!std::getline(iss, token, '|')) return trans;
        trans.id = std::stoi(token);
        
        // 解析交易类型
        if (!std::getline(iss, token, '|')) return trans;
        trans.isIncome = (token == "1");
        
        // 解析分类
        if (!std::getline(iss, token, '|')) return trans;
        trans.category = token;
        
        // 解析日期
        if (!std::getline(iss, token, '|')) return trans;
        trans.date = token;
        
        // 解析备注
        if (!std::getline(iss, token, '|')) return trans;
        trans.note = token;
        
        // 解析金额
        if (!std::getline(iss, token, '|')) return trans;
        trans.amount = std::stol(token);
    } catch (const std::exception&) {
        // 如果解析失败，返回默认构造的交易记录
        return Transaction();
    }
    
    return trans;
}
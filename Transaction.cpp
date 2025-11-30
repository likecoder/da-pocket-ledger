#include "Transaction.h"
#include <sstream>
#include <iostream>

Transaction::Transaction(int id, bool isIncome, const std::string& category, 
                       const std::string& date, long long amount, const std::string& note)
    : id(id), isIncome(isIncome), category(category), date(date), amount(amount), note(note) {}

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

long long Transaction::getAmount() const {
    return amount;
}

std::string Transaction::getNote() const {
    return note;
}

void Transaction::setAmount(long long amount) {
    this->amount = amount;
}

void Transaction::setNote(const std::string& note) {
    this->note = note;
}

std::string Transaction::toString() const {
    std::ostringstream oss;
    oss << id << "," << (isIncome ? "1" : "0") << "," << category << "," 
        << date << "," << amount << "," << note;
    return oss.str();
}

Transaction Transaction::fromString(const std::string& str) {
    std::istringstream iss(str);
    std::string token;
    
    // 解析ID
    std::getline(iss, token, ',');
    int id = std::stoi(token);
    
    // 解析交易类型
    std::getline(iss, token, ',');
    bool isIncome = (token == "1");
    
    // 解析分类
    std::getline(iss, token, ',');
    std::string category = token;
    
    // 解析日期
    std::getline(iss, token, ',');
    std::string date = token;
    
    // 解析金额
    std::getline(iss, token, ',');
    long long amount = std::stoll(token);
    
    // 解析备注
    std::getline(iss, token);
    std::string note = token;
    
    return Transaction(id, isIncome, category, date, amount, note);
}

#include "LedgerManager.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <algorithm>

// 构造函数
LedgerManager::LedgerManager(const std::string& filename) 
    : nextId(1), dataFile(filename) {
    loadDataFromFile();
}

// 析构函数
LedgerManager::~LedgerManager() {
    saveDataToFile();
}

// 获取当前日期字符串 (YYYY-MM-DD格式)
std::string LedgerManager::getCurrentDate() const {
    time_t now = time(0);
    tm* localTime = localtime(&now);
    
    std::ostringstream oss;
    oss << std::put_time(localTime, "%Y-%m-%d");
    return oss.str();
}

// 添加新交易记录
bool LedgerManager::addTransaction(bool isIncome, const std::string& category, 
                                  const std::string& date, const std::string& note, long amount) {
    // 如果日期为空，使用当前日期
    std::string transactionDate = date.empty() ? getCurrentDate() : date;
    
    Transaction trans(nextId, isIncome, category, transactionDate, note, amount);
    transactions.push_back(trans);
    nextId++;
    
    return true;
}

// 根据ID查找交易记录
Transaction* LedgerManager::findTransactionById(int id) {
    for (auto& trans : transactions) {
        if (trans.getId() == id) {
            return &trans;
        }
    }
    return nullptr;
}

// 更新交易记录
bool LedgerManager::updateTransaction(int id, const std::string& note, long amount) {
    Transaction* trans = findTransactionById(id);
    if (trans) {
        trans->setNote(note);
        trans->setAmount(amount);
        return true;
    }
    return false;
}

// 删除交易记录
bool LedgerManager::deleteTransaction(int id) {
    for (auto it = transactions.begin(); it != transactions.end(); ++it) {
        if (it->getId() == id) {
            transactions.erase(it);
            return true;
        }
    }
    return false;
}

// 获取所有交易记录
const std::vector<Transaction>& LedgerManager::getAllTransactions() const {
    return transactions;
}

// 计算总收入
long LedgerManager::getTotalIncome() const {
    long total = 0;
    for (const auto& trans : transactions) {
        if (trans.getIsIncome()) {
            total += trans.getAmount();
        }
    }
    return total;
}

// 计算总支出
long LedgerManager::getTotalExpense() const {
    long total = 0;
    for (const auto& trans : transactions) {
        if (!trans.getIsIncome()) {
            total += trans.getAmount();
        }
    }
    return total;
}

// 计算净资产
long LedgerManager::getNetAssets() const {
    return getTotalIncome() - getTotalExpense();
}

// 按年月筛选交易记录
std::vector<Transaction> LedgerManager::getTransactionsByMonth(int year, int month) const {
    std::vector<Transaction> result;
    
    // 格式化月份为两位数
    std::ostringstream monthStream;
    monthStream << std::setw(2) << std::setfill('0') << month;
    std::string monthStr = monthStream.str();
    
    // 格式化年份
    std::string yearStr = std::to_string(year);
    
    for (const auto& trans : transactions) {
        std::string date = trans.getDate();
        // 检查日期格式是否为YYYY-MM-DD
        if (date.length() >= 7 && date.substr(0, 4) == yearStr && date.substr(5, 2) == monthStr) {
            result.push_back(trans);
        }
    }
    
    return result;
}

// 按分类汇总支出
std::map<std::string, long> LedgerManager::getExpenseByCategory(int year, int month) const {
    std::map<std::string, long> categoryExpenses;
    
    auto monthlyTransactions = getTransactionsByMonth(year, month);
    
    for (const auto& trans : monthlyTransactions) {
        if (!trans.getIsIncome()) {  // 只统计支出
            std::string category = trans.getCategory();
            categoryExpenses[category] += trans.getAmount();
        }
    }
    
    return categoryExpenses;
}

// 从文件加载数据
bool LedgerManager::loadDataFromFile() {
    std::ifstream file(dataFile);
    if (!file.is_open()) {
        // 如果文件不存在，创建空文件
        std::ofstream newFile(dataFile);
        if (newFile.is_open()) {
            newFile.close();
        }
        return false;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            Transaction trans = Transaction::fromString(line);
            if (trans.getId() > 0) {  // 确保解析成功
                transactions.push_back(trans);
                // 更新下一个ID
                if (trans.getId() >= nextId) {
                    nextId = trans.getId() + 1;
                }
            }
        }
    }
    
    file.close();
    return true;
}

// 保存数据到文件
bool LedgerManager::saveDataToFile() const {
    std::ofstream file(dataFile);
    if (!file.is_open()) {
        return false;
    }
    
    for (const auto& trans : transactions) {
        file << trans.toString() << std::endl;
    }
    
    file.close();
    return true;
}

// 显示所有交易记录
void LedgerManager::displayAllTransactions() const {
    if (transactions.empty()) {
        std::cout << "暂无交易记录。" << std::endl;
        return;
    }
    
    std::cout << std::left << std::setw(6) << "编号" 
              << std::setw(12) << "日期" 
              << std::setw(12) << "分类" 
              << std::setw(8) << "类型" 
              << std::setw(12) << "金额(元)" 
              << "备注" << std::endl;
    
    std::cout << std::string(60, '-') << std::endl;
    
    for (const auto& trans : transactions) {
        std::cout << std::left << std::setw(6) << trans.getId()
                  << std::setw(12) << trans.getDate()
                  << std::setw(12) << trans.getCategory()
                  << std::setw(8) << (trans.getIsIncome() ? "收入" : "支出")
                  << std::setw(12) << std::fixed << std::setprecision(2) << trans.getAmountInYuan()
                  << trans.getNote() << std::endl;
    }
}

// 显示资产余额
void LedgerManager::displayBalance() const {
    long income = getTotalIncome();
    long expense = getTotalExpense();
    long netAssets = getNetAssets();
    
    std::cout << "资产余额统计：" << std::endl;
    std::cout << "总收入：" << std::fixed << std::setprecision(2) << (income / 100.0) << " 元" << std::endl;
    std::cout << "总支出：" << std::fixed << std::setprecision(2) << (expense / 100.0) << " 元" << std::endl;
    std::cout << "净资产：" << std::fixed << std::setprecision(2) << (netAssets / 100.0) << " 元" << std::endl;
}

// 显示月度统计报告
void LedgerManager::displayMonthlyReport(int year, int month) const {
    auto monthlyTransactions = getTransactionsByMonth(year, month);
    
    if (monthlyTransactions.empty()) {
        std::cout << year << "年" << month << "月没有交易记录。" << std::endl;
        return;
    }
    
    // 计算月度收支
    long monthlyIncome = 0;
    long monthlyExpense = 0;
    
    for (const auto& trans : monthlyTransactions) {
        if (trans.getIsIncome()) {
            monthlyIncome += trans.getAmount();
        } else {
            monthlyExpense += trans.getAmount();
        }
    }
    
    // 显示月度总览
    std::cout << year << "年" << month << "月收支总览：" << std::endl;
    std::cout << "收入：" << std::fixed << std::setprecision(2) << (monthlyIncome / 100.0) << " 元" << std::endl;
    std::cout << "支出：" << std::fixed << std::setprecision(2) << (monthlyExpense / 100.0) << " 元" << std::endl;
    std::cout << "结余：" << std::fixed << std::setprecision(2) << ((monthlyIncome - monthlyExpense) / 100.0) << " 元" << std::endl;
    
    // 显示分类支出统计
    auto categoryExpenses = getExpenseByCategory(year, month);
    if (!categoryExpenses.empty()) {
        std::cout << "\n支出分类统计：" << std::endl;
        std::cout << std::left << std::setw(20) << "分类" << "金额(元)" << std::endl;
        std::cout << std::string(30, '-') << std::endl;
        
        for (const auto& pair : categoryExpenses) {
            std::cout << std::left << std::setw(20) << pair.first 
                      << std::fixed << std::setprecision(2) << (pair.second / 100.0) << std::endl;
        }
    }
}
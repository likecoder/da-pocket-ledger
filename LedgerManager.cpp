#include "LedgerManager.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <sstream>

LedgerManager::LedgerManager(const std::string& filename) : filename(filename), nextId(1) {
    loadData();
}

LedgerManager::~LedgerManager() {
    saveData();
}

void LedgerManager::addTransaction(bool isIncome, const std::string& category, 
                                  const std::string& date, long long amount, const std::string& note) {
    int id = generateNextId();
    Transaction transaction(id, isIncome, category, date, amount, note);
    transactions.push_back(transaction);
    std::cout << "交易记录添加成功！ID: " << id << std::endl;
}

bool LedgerManager::deleteTransaction(int id) {
    int index = findTransactionIndex(id);
    if (index != -1) {
        transactions.erase(transactions.begin() + index);
        std::cout << "交易记录删除成功！ID: " << id << std::endl;
        return true;
    } else {
        std::cout << "未找到ID为 " << id << " 的交易记录！" << std::endl;
        return false;
    }
}

bool LedgerManager::updateTransaction(int id, long long newAmount, const std::string& newNote) {
    int index = findTransactionIndex(id);
    if (index != -1) {
        transactions[index].setAmount(newAmount);
        transactions[index].setNote(newNote);
        std::cout << "交易记录更新成功！ID: " << id << std::endl;
        return true;
    } else {
        std::cout << "未找到ID为 " << id << " 的交易记录！" << std::endl;
        return false;
    }
}

void LedgerManager::viewAllTransactions() const {
    if (transactions.empty()) {
        std::cout << "暂无交易记录！" << std::endl;
        return;
    }
    
    std::cout << std::setw(8) << std::left << "ID" 
              << std::setw(12) << std::left << "日期" 
              << std::setw(12) << std::left << "分类" 
              << std::setw(8) << std::left << "类型" 
              << std::setw(12) << std::left << "金额" 
              << "备注" << std::endl;
    std::cout << "--------------------------------------------------------------" << std::endl;
    
    for (const auto& transaction : transactions) {
        double amountInCurrency = static_cast<double>(transaction.getAmount()) / 100.0;
        std::cout << std::setw(8) << std::left << transaction.getId() 
                  << std::setw(12) << std::left << transaction.getDate() 
                  << std::setw(12) << std::left << transaction.getCategory() 
                  << std::setw(8) << std::left << (transaction.getIsIncome() ? "收入" : "支出") 
                  << std::setw(12) << std::left << std::fixed << std::setprecision(2) << amountInCurrency 
                  << transaction.getNote() << std::endl;
    }
}

void LedgerManager::checkBalance() const {
    long long totalIncome = 0;
    long long totalExpense = 0;
    
    for (const auto& transaction : transactions) {
        if (transaction.getIsIncome()) {
            totalIncome += transaction.getAmount();
        } else {
            totalExpense += transaction.getAmount();
        }
    }
    
    long long balance = totalIncome - totalExpense;
    double incomeInCurrency = static_cast<double>(totalIncome) / 100.0;
    double expenseInCurrency = static_cast<double>(totalExpense) / 100.0;
    double balanceInCurrency = static_cast<double>(balance) / 100.0;
    
    std::cout << "资产余额查询结果：" << std::endl;
    std::cout << "总收入：" << std::fixed << std::setprecision(2) << incomeInCurrency << " 元" << std::endl;
    std::cout << "总支出：" << std::fixed << std::setprecision(2) << expenseInCurrency << " 元" << std::endl;
    std::cout << "净资产：" << std::fixed << std::setprecision(2) << balanceInCurrency << " 元" << std::endl;
}

void LedgerManager::analyzeMonth(int year, int month) const {
    long long monthIncome = 0;
    long long monthExpense = 0;
    std::map<std::string, long long> expenseByCategory;
    
    // 构建年月字符串，格式：YYYY-MM
    std::ostringstream oss;
    oss << std::setw(4) << std::setfill('0') << year << "-" 
        << std::setw(2) << std::setfill('0') << month;
    std::string yearMonth = oss.str();
    
    for (const auto& transaction : transactions) {
        if (transaction.getDate().substr(0, 7) == yearMonth) {
            if (transaction.getIsIncome()) {
                monthIncome += transaction.getAmount();
            } else {
                monthExpense += transaction.getAmount();
                expenseByCategory[transaction.getCategory()] += transaction.getAmount();
            }
        }
    }
    
    double incomeInCurrency = static_cast<double>(monthIncome) / 100.0;
    double expenseInCurrency = static_cast<double>(monthExpense) / 100.0;
    double balanceInCurrency = static_cast<double>(monthIncome - monthExpense) / 100.0;
    
    std::cout << year << "年" << month << "月收支分析报告：" << std::endl;
    std::cout << "--------------------------------------------------------------" << std::endl;
    std::cout << "总收入：" << std::fixed << std::setprecision(2) << incomeInCurrency << " 元" << std::endl;
    std::cout << "总支出：" << std::fixed << std::setprecision(2) << expenseInCurrency << " 元" << std::endl;
    std::cout << "当月结余：" << std::fixed << std::setprecision(2) << balanceInCurrency << " 元" << std::endl;
    
    if (!expenseByCategory.empty()) {
        std::cout << "\n支出分类汇总：" << std::endl;
        for (const auto& pair : expenseByCategory) {
            double amountInCurrency = static_cast<double>(pair.second) / 100.0;
            std::cout << pair.first << ": " << std::fixed << std::setprecision(2) << amountInCurrency << " 元" << std::endl;
        }
    } else {
        std::cout << "\n当月无支出记录！" << std::endl;
    }
}

void LedgerManager::saveData() const {
    std::ofstream file(filename);
    if (file.is_open()) {
        for (const auto& transaction : transactions) {
            file << transaction.toString() << std::endl;
        }
        file.close();
        // std::cout << "数据保存成功！" << std::endl;
    } else {
        std::cout << "无法打开文件进行保存！" << std::endl;
    }
}

void LedgerManager::loadData() {
    std::ifstream file(filename);
    if (file.is_open()) {
        transactions.clear();
        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty()) {
                Transaction transaction = Transaction::fromString(line);
                transactions.push_back(transaction);
                if (transaction.getId() >= nextId) {
                    nextId = transaction.getId() + 1;
                }
            }
        }
        file.close();
        std::cout << "成功加载 " << transactions.size() << " 条交易记录！" << std::endl;
    } else {
        std::cout << "无法打开文件加载数据，将创建新的账本！" << std::endl;
    }
}

int LedgerManager::generateNextId() {
    return nextId++;
}

int LedgerManager::findTransactionIndex(int id) const {
    for (size_t i = 0; i < transactions.size(); ++i) {
        if (transactions[i].getId() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

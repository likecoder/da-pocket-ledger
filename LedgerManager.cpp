#include "LedgerManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>

// 构造函数
LedgerManager::LedgerManager(const std::string& dataFile) 
    : dataFile(dataFile), nextId(1) {
    loadData();
}

// 析构函数
LedgerManager::~LedgerManager() {
    saveData();
}

// 从文件加载数据
void LedgerManager::loadData() {
    std::ifstream file(dataFile);
    if (!file.is_open()) {
        std::cout << "数据文件不存在，将创建新文件。" << std::endl;
        return;
    }

    transactions.clear();
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> parts;

        while (std::getline(ss, token, '|')) {
            parts.push_back(token);
        }

        if (parts.size() == 6) {
            int id = std::stoi(parts[0]);
            bool isIncome = (parts[1] == "1");
            std::string category = parts[2];
            std::string date = parts[3];
            std::string remark = parts[4];
            long long amount = std::stoll(parts[5]);

            transactions.emplace_back(id, isIncome, category, date, remark, amount);

            if (id >= nextId) {
                nextId = id + 1;
            }
        }
    }

    file.close();
    std::cout << "数据加载完成。共 " << transactions.size() << " 条记录。" << std::endl;
}

// 保存数据到文件
void LedgerManager::saveData() const {
    std::ofstream file(dataFile);
    if (!file.is_open()) {
        std::cerr << "无法打开数据文件进行保存！" << std::endl;
        return;
    }

    for (const auto& transaction : transactions) {
        file << transaction.getId() << "|";
        file << (transaction.getIsIncome() ? "1" : "0") << "|";
        file << transaction.getCategory() << "|";
        file << transaction.getDate() << "|";
        file << transaction.getRemark() << "|";
        file << transaction.getAmount() << std::endl;
    }

    file.close();
    std::cout << "数据已保存到文件。" << std::endl;
}

// 添加交易记录
void LedgerManager::addTransaction(bool isIncome, const std::string& category, 
                                     const std::string& date, const std::string& remark, long long amount) {
    Transaction transaction(nextId++, isIncome, category, date, remark, amount);
    transactions.push_back(transaction);
    std::cout << "交易记录添加成功！编号: " << transaction.getId() << std::endl;
}

// 查看所有交易记录
void LedgerManager::viewAllTransactions() const {
    if (transactions.empty()) {
        std::cout << "暂无交易记录。" << std::endl;
        return;
    }

    std::cout << std::setw(8) << "编号" << std::setw(12) << "日期" << std::setw(15) << "分类" 
              << std::setw(10) << "类型" << std::setw(15) << "金额" << std::setw(20) << "备注" << std::endl;
    std::cout << "-------------------------------------------------------------------------------------------------" << std::endl;

    for (const auto& transaction : transactions) {
        std::cout << std::setw(8) << transaction.getId() 
                  << std::setw(12) << transaction.getDate() 
                  << std::setw(15) << transaction.getCategory() 
                  << std::setw(10) << (transaction.getIsIncome() ? "收入" : "支出") 
                  << std::setw(15) << transaction.getAmountString() 
                  << std::setw(20) << transaction.getRemark() << std::endl;
    }
}

// 查询资产余额
void LedgerManager::checkBalance() const {
    long long incomeTotal = 0;
    long long expenseTotal = 0;

    for (const auto& transaction : transactions) {
        if (transaction.getIsIncome()) {
            incomeTotal += transaction.getAmount();
        } else {
            expenseTotal += transaction.getAmount();
        }
    }

    long long balance = incomeTotal - expenseTotal;

    std::cout << "资产余额查询结果：" << std::endl;
    std::cout << "总收入: " << Transaction(0, true, "", "", "", incomeTotal).getAmountString() << std::endl;
    std::cout << "总支出: " << Transaction(0, false, "", "", "", expenseTotal).getAmountString() << std::endl;
    std::cout << "当前余额: " << Transaction(0, true, "", "", "", balance).getAmountString() << std::endl;
}

// 查找交易记录 by ID
Transaction* LedgerManager::findTransactionById(int id) {
    for (auto& transaction : transactions) {
        if (transaction.getId() == id) {
            return &transaction;
        }
    }
    return nullptr;
}

// 修改交易记录
void LedgerManager::editTransaction(int id) {
    Transaction* transaction = findTransactionById(id);
    if (!transaction) {
        std::cout << "未找到编号为 " << id << " 的交易记录。" << std::endl;
        return;
    }

    std::cout << "当前交易记录信息：" << std::endl;
    std::cout << "编号: " << transaction->getId() << std::endl;
    std::cout << "类型: " << (transaction->getIsIncome() ? "收入" : "支出") << std::endl;
    std::cout << "分类: " << transaction->getCategory() << std::endl;
    std::cout << "日期: " << transaction->getDate() << std::endl;
    std::cout << "金额: " << transaction->getAmountString() << std::endl;
    std::cout << "备注: " << transaction->getRemark() << std::endl;

    int choice;
    std::cout << "请选择要修改的项目：" << std::endl;
    std::cout << "1. 金额" << std::endl;
    std::cout << "2. 备注" << std::endl;
    std::cout << "3. 同时修改金额和备注" << std::endl;
    std::cout << "请输入选择 (1-3): ";
    std::cin >> choice;

    long long newAmount = transaction->getAmount();
    std::string newRemark = transaction->getRemark();

    if (choice == 1 || choice == 3) {
        double amountDouble;
        std::cout << "请输入新的金额: ";
        std::cin >> amountDouble;
        newAmount = static_cast<long long>(amountDouble * 100);
    }

    if (choice == 2 || choice == 3) {
        std::cin.ignore(); // 忽略之前输入的换行符
        std::cout << "请输入新的备注: ";
        std::getline(std::cin, newRemark);
    }

    transaction->setAmount(newAmount);
    transaction->setRemark(newRemark);

    std::cout << "交易记录修改成功！" << std::endl;
}

// 删除交易记录
void LedgerManager::deleteTransaction(int id) {
    Transaction* transaction = findTransactionById(id);
    if (!transaction) {
        std::cout << "未找到编号为 " << id << " 的交易记录。" << std::endl;
        return;
    }

    std::cout << "确认删除以下交易记录？" << std::endl;
    std::cout << "编号: " << transaction->getId() << std::endl;
    std::cout << "类型: " << (transaction->getIsIncome() ? "收入" : "支出") << std::endl;
    std::cout << "分类: " << transaction->getCategory() << std::endl;
    std::cout << "日期: " << transaction->getDate() << std::endl;
    std::cout << "金额: " << transaction->getAmountString() << std::endl;
    std::cout << "备注: " << transaction->getRemark() << std::endl;

    char confirm;
    std::cout << "请输入 'Y' 或 'y' 确认删除，其他键取消: ";
    std::cin >> confirm;

    if (confirm == 'Y' || confirm == 'y') {
        for (auto it = transactions.begin(); it != transactions.end(); ++it) {
            if (it->getId() == id) {
                transactions.erase(it);
                break;
            }
        }
        std::cout << "交易记录删除成功！" << std::endl;
    } else {
        std::cout << "删除操作已取消。" << std::endl;
    }
}

// 统计分析功能 (按年月)
void LedgerManager::generateMonthlyReport(int year, int month) const {
    if (transactions.empty()) {
        std::cout << "暂无交易记录。" << std::endl;
        return;
    }

    long long monthlyIncome = 0;
    long long monthlyExpense = 0;
    std::map<std::string, long long> expenseByCategory;

    // 构建年月字符串，用于匹配交易日期
    std::stringstream ss;
    ss << std::setw(4) << std::setfill('0') << year << "-" 
       << std::setw(2) << std::setfill('0') << month;
    std::string targetMonth = ss.str();

    for (const auto& transaction : transactions) {
        if (transaction.getDate().substr(0, 7) == targetMonth) {
            if (transaction.getIsIncome()) {
                monthlyIncome += transaction.getAmount();
            } else {
                monthlyExpense += transaction.getAmount();
                expenseByCategory[transaction.getCategory()] += transaction.getAmount();
            }
        }
    }

    long long monthlyBalance = monthlyIncome - monthlyExpense;

    std::cout << "=========================================" << std::endl;
    std::cout << "          " << year << "年" << month << "月收支报告" << std::endl;
    std::cout << "=========================================" << std::endl;
    std::cout << "本月总收入: " << Transaction(0, true, "", "", "", monthlyIncome).getAmountString() << std::endl;
    std::cout << "本月总支出: " << Transaction(0, false, "", "", "", monthlyExpense).getAmountString() << std::endl;
    std::cout << "本月余额: " << Transaction(0, true, "", "", "", monthlyBalance).getAmountString() << std::endl;
    std::cout << std::endl;

    if (!expenseByCategory.empty()) {
        std::cout << "支出分类汇总：" << std::endl;
        for (const auto& pair : expenseByCategory) {
            std::cout << std::setw(15) << pair.first << " : " 
                      << Transaction(0, false, "", "", "", pair.second).getAmountString() << std::endl;
        }
    } else {
        std::cout << "本月没有支出记录。" << std::endl;
    }

    std::cout << "=========================================" << std::endl;
}
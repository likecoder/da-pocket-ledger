#ifndef LEDGERMANAGER_H
#define LEDGERMANAGER_H

#include <vector>
#include <string>
#include <map>
#include "Transaction.h"

class LedgerManager {
private:
    std::vector<Transaction> transactions;
    std::string dataFile; // 数据文件路径
    int nextId; // 下一个要分配的交易编号

    // 从文件加载数据
    void loadData();
    // 保存数据到文件
    void saveData() const;

public:
    // 构造函数
    LedgerManager(const std::string& dataFile = "ledger_data.txt");
    // 析构函数
    ~LedgerManager();

    // 添加交易记录
    void addTransaction(bool isIncome, const std::string& category, 
                        const std::string& date, const std::string& remark, long long amount);

    // 查看所有交易记录
    void viewAllTransactions() const;

    // 查询资产余额
    void checkBalance() const;

    // 修改交易记录
    void editTransaction(int id);

    // 删除交易记录
    void deleteTransaction(int id);

    // 统计分析功能 (按年月)
    void generateMonthlyReport(int year, int month) const;

    // 查找交易记录 by ID
    Transaction* findTransactionById(int id);
};

#endif // LEDGERMANAGER_H
#ifndef LEDGERMANAGER_H
#define LEDGERMANAGER_H

#include <vector>
#include <string>
#include <map>
#include "Transaction.h"

class LedgerManager {
public:
    // 构造函数
    LedgerManager(const std::string& filename);
    
    // 析构函数
    ~LedgerManager();
    
    // 添加交易记录
    void addTransaction(bool isIncome, const std::string& category, 
                       const std::string& date, long long amount, const std::string& note);
    
    // 删除交易记录
    bool deleteTransaction(int id);
    
    // 修改交易记录
    bool updateTransaction(int id, long long newAmount, const std::string& newNote);
    
    // 查看所有交易记录
    void viewAllTransactions() const;
    
    // 查询资产余额
    void checkBalance() const;
    
    // 统计指定年月的收支情况
    void analyzeMonth(int year, int month) const;
    
    // 保存数据到文件
    void saveData() const;
    
    // 从文件加载数据
    void loadData();

private:
    std::vector<Transaction> transactions;  // 交易记录列表
    std::string filename;                   // 数据文件名
    int nextId;                             // 下一个可用的交易编号
    
    // 生成唯一交易编号
    int generateNextId();
    
    // 查找交易记录在vector中的索引
    int findTransactionIndex(int id) const;
};

#endif // LEDGERMANAGER_H

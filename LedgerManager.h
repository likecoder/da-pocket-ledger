#ifndef LEDGERMANAGER_H
#define LEDGERMANAGER_H

#include "Transaction.h"
#include <vector>
#include <string>
#include <map>

class LedgerManager {
private:
    std::vector<Transaction> transactions;  // 存储所有交易记录
    int nextId;                             // 下一个可用的交易ID
    std::string dataFile;                   // 数据文件路径
    
    // 获取当前日期字符串 (YYYY-MM-DD格式)
    std::string getCurrentDate() const;
    
public:
    // 构造函数
    LedgerManager(const std::string& filename = "ledger_data.txt");
    
    // 析构函数
    ~LedgerManager();
    
    // 添加新交易记录
    bool addTransaction(bool isIncome, const std::string& category, 
                       const std::string& date, const std::string& note, long amount);
    
    // 根据ID查找交易记录
    Transaction* findTransactionById(int id);
    
    // 更新交易记录
    bool updateTransaction(int id, const std::string& note, long amount);
    
    // 删除交易记录
    bool deleteTransaction(int id);
    
    // 获取所有交易记录
    const std::vector<Transaction>& getAllTransactions() const;
    
    // 计算总收入
    long getTotalIncome() const;
    
    // 计算总支出
    long getTotalExpense() const;
    
    // 计算净资产
    long getNetAssets() const;
    
    // 按年月筛选交易记录
    std::vector<Transaction> getTransactionsByMonth(int year, int month) const;
    
    // 按分类汇总支出
    std::map<std::string, long> getExpenseByCategory(int year, int month) const;
    
    // 从文件加载数据
    bool loadDataFromFile();
    
    // 保存数据到文件
    bool saveDataToFile() const;
    
    // 显示所有交易记录
    void displayAllTransactions() const;
    
    // 显示资产余额
    void displayBalance() const;
    
    // 显示月度统计报告
    void displayMonthlyReport(int year, int month) const;
};

#endif // LEDGERMANAGER_H
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class Transaction {
public:
    // 构造函数
    Transaction(int id, bool isIncome, const std::string& category, 
                const std::string& date, long long amount, const std::string& note);
    
    // 获取交易ID
    int getId() const;
    
    // 获取交易类型（true为收入，false为支出）
    bool getIsIncome() const;
    
    // 获取交易分类
    std::string getCategory() const;
    
    // 获取交易日期
    std::string getDate() const;
    
    // 获取交易金额（最小货币单位）
    long long getAmount() const;
    
    // 获取交易备注
    std::string getNote() const;
    
    // 设置交易金额
    void setAmount(long long amount);
    
    // 设置交易备注
    void setNote(const std::string& note);
    
    // 转换为字符串格式，用于文件存储
    std::string toString() const;
    
    // 从字符串解析交易记录
    static Transaction fromString(const std::string& str);

private:
    int id;                 // 唯一交易编号
    bool isIncome;          // 交易类型：true-收入，false-支出
    std::string category;   // 交易分类
    std::string date;       // 交易日期（格式：YYYY-MM-DD）
    long long amount;       // 交易金额（最小货币单位，如分）
    std::string note;       // 交易备注
};

#endif // TRANSACTION_H

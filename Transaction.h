#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class Transaction {
private:
    int id;                     // 交易唯一编号
    bool isIncome;              // 交易类型：true为收入，false为支出
    std::string category;       // 交易分类
    std::string date;           // 交易日期 (YYYY-MM-DD格式)
    std::string note;           // 备注信息
    long amount;                // 金额（以分为单位，避免浮点数误差）

public:
    // 构造函数
    Transaction(int id, bool isIncome, const std::string& category, 
                const std::string& date, const std::string& note, long amount);
    
    // 默认构造函数
    Transaction();
    
    // 获取器方法
    int getId() const;
    bool getIsIncome() const;
    std::string getCategory() const;
    std::string getDate() const;
    std::string getNote() const;
    long getAmount() const;
    
    // 设置器方法
    void setId(int id);
    void setIsIncome(bool isIncome);
    void setCategory(const std::string& category);
    void setDate(const std::string& date);
    void setNote(const std::string& note);
    void setAmount(long amount);
    
    // 将金额从分转换为元（用于显示）
    double getAmountInYuan() const;
    
    // 将元转换为分（用于存储）
    static long yuanToFen(double yuan);
    
    // 格式化输出交易信息
    std::string toString() const;
    
    // 从字符串解析交易信息（用于文件读取）
    static Transaction fromString(const std::string& str);
};

#endif // TRANSACTION_H
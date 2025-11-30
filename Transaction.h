#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class Transaction {
private:
    int id;
    bool isIncome; // true: 收入, false: 支出
    std::string category;
    std::string date; // 格式: YYYY-MM-DD
    std::string remark;
    long long amount; // 最小货币单位, 例如: 100 代表 1.00 元

public:
    // 构造函数
    Transaction();
    Transaction(int id, bool isIncome, const std::string& category, 
                const std::string& date, const std::string& remark, long long amount);

    // Getter 方法
    int getId() const;
    bool getIsIncome() const;
    std::string getCategory() const;
    std::string getDate() const;
    std::string getRemark() const;
    long long getAmount() const;

    // Setter 方法
    void setId(int id);
    void setIsIncome(bool isIncome);
    void setCategory(const std::string& category);
    void setDate(const std::string& date);
    void setRemark(const std::string& remark);
    void setAmount(long long amount);

    // 转换金额为字符串 (标准货币单位)
    std::string getAmountString() const;
};

#endif // TRANSACTION_H
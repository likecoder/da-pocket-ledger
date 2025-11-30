#include "LedgerManager.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

class PocketLedgerApp {
private:
    LedgerManager ledger;
    
    // 清除输入缓冲区
    void clearInputBuffer() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    // 获取用户输入的整数
    int getIntInput(const std::string& prompt) {
        int value;
        while (true) {
            std::cout << prompt;
            std::cin >> value;
            if (std::cin.fail()) {
                std::cout << "输入无效，请输入一个整数。" << std::endl;
                clearInputBuffer();
            } else {
                clearInputBuffer();
                return value;
            }
        }
    }
    
    // 获取用户输入的字符串
    std::string getStringInput(const std::string& prompt) {
        std::string value;
        std::cout << prompt;
        std::getline(std::cin, value);
        return value;
    }
    
    // 获取用户输入的金额（以元为单位）
    double getAmountInput(const std::string& prompt) {
        double value;
        while (true) {
            std::cout << prompt;
            std::cin >> value;
            if (std::cin.fail() || value < 0) {
                std::cout << "输入无效，请输入一个非负数。" << std::endl;
                clearInputBuffer();
            } else {
                clearInputBuffer();
                return value;
            }
        }
    }
    
    // 显示主菜单
    void displayMainMenu() {
        std::cout << "\n===== 个人记账本 =====" << std::endl;
        std::cout << "1. 添加交易记录" << std::endl;
        std::cout << "2. 查看所有交易记录" << std::endl;
        std::cout << "3. 查询资产余额" << std::endl;
        std::cout << "4. 修改交易记录" << std::endl;
        std::cout << "5. 删除交易记录" << std::endl;
        std::cout << "6. 月度统计分析" << std::endl;
        std::cout << "0. 退出程序" << std::endl;
        std::cout << "=====================" << std::endl;
        std::cout << "请选择操作 (0-6): ";
    }
    
    // 添加交易记录
    void addTransaction() {
        std::cout << "\n----- 添加交易记录 -----" << std::endl;
        
        // 获取交易类型
        int typeChoice;
        while (true) {
            typeChoice = getIntInput("交易类型 (1-收入, 2-支出): ");
            if (typeChoice == 1 || typeChoice == 2) {
                break;
            }
            std::cout << "输入无效，请选择1或2。" << std::endl;
        }
        bool isIncome = (typeChoice == 1);
        
        // 获取交易分类
        std::string category = getStringInput("交易分类: ");
        
        // 获取交易日期
        std::string date = getStringInput("交易日期 (YYYY-MM-DD，留空使用当前日期): ");
        
        // 获取交易金额
        double amount = getAmountInput("交易金额 (元): ");
        long amountInFen = Transaction::yuanToFen(amount);
        
        // 获取备注
        std::string note = getStringInput("备注 (可选): ");
        
        // 添加交易记录
        if (ledger.addTransaction(isIncome, category, date, note, amountInFen)) {
            std::cout << "交易记录添加成功！" << std::endl;
        } else {
            std::cout << "交易记录添加失败！" << std::endl;
        }
    }
    
    // 修改交易记录
    void updateTransaction() {
        std::cout << "\n----- 修改交易记录 -----" << std::endl;
        
        // 显示所有交易记录
        ledger.displayAllTransactions();
        
        // 获取要修改的交易ID
        int id = getIntInput("请输入要修改的交易记录编号: ");
        
        // 查找交易记录
        Transaction* trans = ledger.findTransactionById(id);
        if (!trans) {
            std::cout << "未找到编号为 " << id << " 的交易记录。" << std::endl;
            return;
        }
        
        // 显示当前交易信息
        std::cout << "\n当前交易信息：" << std::endl;
        std::cout << "编号: " << trans->getId() << std::endl;
        std::cout << "类型: " << (trans->getIsIncome() ? "收入" : "支出") << std::endl;
        std::cout << "分类: " << trans->getCategory() << std::endl;
        std::cout << "日期: " << trans->getDate() << std::endl;
        std::cout << "金额: " << std::fixed << std::setprecision(2) << trans->getAmountInYuan() << " 元" << std::endl;
        std::cout << "备注: " << trans->getNote() << std::endl;
        
        // 获取新的交易金额
        double newAmount = getAmountInput("新的交易金额 (元): ");
        long newAmountInFen = Transaction::yuanToFen(newAmount);
        
        // 获取新的备注
        std::string newNote = getStringInput("新的备注: ");
        
        // 更新交易记录
        if (ledger.updateTransaction(id, newNote, newAmountInFen)) {
            std::cout << "交易记录修改成功！" << std::endl;
        } else {
            std::cout << "交易记录修改失败！" << std::endl;
        }
    }
    
    // 删除交易记录
    void deleteTransaction() {
        std::cout << "\n----- 删除交易记录 -----" << std::endl;
        
        // 显示所有交易记录
        ledger.displayAllTransactions();
        
        // 获取要删除的交易ID
        int id = getIntInput("请输入要删除的交易记录编号: ");
        
        // 确认删除
        std::string confirm = getStringInput("确认删除此记录？(y/n): ");
        if (confirm != "y" && confirm != "Y") {
            std::cout << "删除操作已取消。" << std::endl;
            return;
        }
        
        // 删除交易记录
        if (ledger.deleteTransaction(id)) {
            std::cout << "交易记录删除成功！" << std::endl;
        } else {
            std::cout << "交易记录删除失败！" << std::endl;
        }
    }
    
    // 月度统计分析
    void monthlyStatistics() {
        std::cout << "\n----- 月度统计分析 -----" << std::endl;
        
        // 获取年份
        int year = getIntInput("请输入年份: ");
        
        // 获取月份
        int month;
        while (true) {
            month = getIntInput("请输入月份 (1-12): ");
            if (month >= 1 && month <= 12) {
                break;
            }
            std::cout << "输入无效，请输入1-12之间的数字。" << std::endl;
        }
        
        // 显示月度统计报告
        ledger.displayMonthlyReport(year, month);
    }
    
public:
    // 构造函数
    PocketLedgerApp() : ledger("ledger_data.txt") {}
    
    // 运行应用程序
    void run() {
        std::cout << "欢迎使用个人记账本程序！" << std::endl;
        
        int choice;
        do {
            displayMainMenu();
            std::cin >> choice;
            
            if (std::cin.fail()) {
                std::cout << "输入无效，请输入0-6之间的数字。" << std::endl;
                clearInputBuffer();
                continue;
            }
            
            clearInputBuffer();
            
            switch (choice) {
                case 1:
                    addTransaction();
                    break;
                case 2:
                    std::cout << "\n----- 所有交易记录 -----" << std::endl;
                    ledger.displayAllTransactions();
                    break;
                case 3:
                    std::cout << "\n----- 资产余额 -----" << std::endl;
                    ledger.displayBalance();
                    break;
                case 4:
                    updateTransaction();
                    break;
                case 5:
                    deleteTransaction();
                    break;
                case 6:
                    monthlyStatistics();
                    break;
                case 0:
                    std::cout << "感谢使用个人记账本程序，再见！" << std::endl;
                    break;
                default:
                    std::cout << "无效选择，请输入0-6之间的数字。" << std::endl;
                    break;
            }
            
            if (choice != 0) {
                std::cout << "\n按回车键继续..." << std::endl;
                clearInputBuffer();
                std::cin.get();
            }
        } while (choice != 0);
    }
};

int main() {
    PocketLedgerApp app;
    app.run();
    return 0;
}
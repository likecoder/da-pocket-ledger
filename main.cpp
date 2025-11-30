#include <iostream>
#include <string>
#include <iomanip>
#include "LedgerManager.h"

using namespace std;

// 显示主菜单
void showMainMenu() {
    cout << "=========================================" << endl;
    cout << "          个人记账本系统 v1.0" << endl;
    cout << "=========================================" << endl;
    cout << "1. 添加交易记录" << endl;
    cout << "2. 查看所有记录" << endl;
    cout << "3. 查询资产余额" << endl;
    cout << "4. 修改交易记录" << endl;
    cout << "5. 删除交易记录" << endl;
    cout << "6. 生成月度报告" << endl;
    cout << "0. 退出系统" << endl;
    cout << "=========================================" << endl;
    cout << "请输入您的选择 (0-6): ";
}

// 添加交易记录的用户交互
void addTransactionInteraction(LedgerManager& manager) {
    int type;
    string category, date, remark;
    double amountDouble;
    long long amount;

    cout << "=========================================" << endl;
    cout << "              添加交易记录" << endl;
    cout << "=========================================" << endl;

    // 选择交易类型
    while (true) {
        cout << "请选择交易类型：1. 收入  2. 支出" << endl;
        cout << "请输入选择 (1-2): ";
        cin >> type;
        if (type == 1 || type == 2) {
            break;
        }
        cout << "输入错误，请重新输入！" << endl;
    }

    // 输入分类
    cin.ignore(); // 忽略之前输入的换行符
    cout << "请输入分类标签: ";
    getline(cin, category);

    // 输入日期
    while (true) {
        cout << "请输入交易日期 (格式: YYYY-MM-DD): ";
        getline(cin, date);
        // 简单的日期格式验证
        if (date.length() == 10 && date[4] == '-' && date[7] == '-') {
            break;
        }
        cout << "日期格式错误，请重新输入！" << endl;
    }

    // 输入金额
    while (true) {
        cout << "请输入交易金额: ";
        cin >> amountDouble;
        if (amountDouble >= 0) {
            break;
        }
        cout << "金额不能为负数，请重新输入！" << endl;
    }
    amount = static_cast<long long>(amountDouble * 100);

    // 输入备注
    cin.ignore(); // 忽略之前输入的换行符
    cout << "请输入备注信息: ";
    getline(cin, remark);

    // 添加交易记录
    manager.addTransaction(type == 1, category, date, remark, amount);

    cout << "=========================================" << endl;
}

// 主函数
int main() {
    LedgerManager manager;
    int choice;

    while (true) {
        showMainMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                // 添加交易记录
                addTransactionInteraction(manager);
                break;
            case 2:
                // 查看所有记录
                cout << "=========================================" << endl;
                cout << "              所有交易记录" << endl;
                cout << "=========================================" << endl;
                manager.viewAllTransactions();
                cout << "=========================================" << endl;
                break;
            case 3:
                // 查询资产余额
                cout << "=========================================" << endl;
                cout << "              资产余额查询" << endl;
                cout << "=========================================" << endl;
                manager.checkBalance();
                cout << "=========================================" << endl;
                break;
            case 4:
                // 修改交易记录
                { 
                    int id;
                    cout << "=========================================" << endl;
                    cout << "              修改交易记录" << endl;
                    cout << "=========================================" << endl;
                    cout << "请输入要修改的交易记录编号: ";
                    cin >> id;
                    manager.editTransaction(id);
                    cout << "=========================================" << endl;
                }
                break;
            case 5:
                // 删除交易记录
                { 
                    int id;
                    cout << "=========================================" << endl;
                    cout << "              删除交易记录" << endl;
                    cout << "=========================================" << endl;
                    cout << "请输入要删除的交易记录编号: ";
                    cin >> id;
                    manager.deleteTransaction(id);
                    cout << "=========================================" << endl;
                }
                break;
            case 6:
                // 生成月度报告
                { 
                    int year, month;
                    cout << "=========================================" << endl;
                    cout << "              生成月度报告" << endl;
                    cout << "=========================================" << endl;
                    cout << "请输入年份 (例如: 2024): ";
                    cin >> year;
                    while (true) {
                        cout << "请输入月份 (1-12): ";
                        cin >> month;
                        if (month >= 1 && month <= 12) {
                            break;
                        }
                        cout << "月份输入错误，请重新输入！" << endl;
                    }
                    manager.generateMonthlyReport(year, month);
                }
                break;
            case 0:
                // 退出系统
                cout << "感谢使用个人记账本系统！再见！" << endl;
                return 0;
            default:
                cout << "输入错误，请重新输入！" << endl;
                break;
        }

        // 等待用户按回车键继续
        cout << endl << "请按回车键继续...";
        cin.ignore(); // 忽略之前输入的换行符
        cin.get();
        system("cls"); // 清屏
    }

    return 0;
}
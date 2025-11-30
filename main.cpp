#include <iostream>
#include <string>
#include "LedgerManager.h"

using namespace std;

void showMenu() {
    cout << "\n========================================" << endl;
    cout << "           个人记账本系统" << endl;
    cout << "========================================" << endl;
    cout << "1. 添加交易记录" << endl;
    cout << "2. 查看所有记录" << endl;
    cout << "3. 查询资产余额" << endl;
    cout << "4. 修改交易记录" << endl;
    cout << "5. 删除交易记录" << endl;
    cout << "6. 月度收支分析" << endl;
    cout << "0. 退出系统" << endl;
    cout << "========================================" << endl;
    cout << "请选择操作：";
}

int main() {
    LedgerManager ledger("ledger_data.txt");
    int choice;
    
    while (true) {
        showMenu();
        cin >> choice;
        cin.ignore(); // 忽略换行符
        
        switch (choice) {
            case 1: {
                bool isIncome;
                string category, date, note;
                double amount;
                
                cout << "请选择交易类型（1-收入，0-支出）：";
                int type;
                cin >> type;
                isIncome = (type == 1);
                cin.ignore();
                
                cout << "请输入交易分类：";
                getline(cin, category);
                
                cout << "请输入交易日期（格式：YYYY-MM-DD）：";
                getline(cin, date);
                
                cout << "请输入交易金额（元）：";
                cin >> amount;
                cin.ignore();
                
                // 转换为最小货币单位（分）
                long long amountInCents = static_cast<long long>(amount * 100 + 0.5); // 四舍五入
                
                cout << "请输入交易备注：";
                getline(cin, note);
                
                ledger.addTransaction(isIncome, category, date, amountInCents, note);
                break;
            }
            case 2:
                ledger.viewAllTransactions();
                break;
            case 3:
                ledger.checkBalance();
                break;
            case 4: {
                int id;
                double newAmount;
                string newNote;
                
                cout << "请输入要修改的交易记录ID：";
                cin >> id;
                cin.ignore();
                
                cout << "请输入新的交易金额（元）：";
                cin >> newAmount;
                cin.ignore();
                
                long long newAmountInCents = static_cast<long long>(newAmount * 100 + 0.5);
                
                cout << "请输入新的交易备注：";
                getline(cin, newNote);
                
                ledger.updateTransaction(id, newAmountInCents, newNote);
                break;
            }
            case 5: {
                int id;
                cout << "请输入要删除的交易记录ID：";
                cin >> id;
                cin.ignore();
                ledger.deleteTransaction(id);
                break;
            }
            case 6: {
                int year, month;
                cout << "请输入要分析的年份：";
                cin >> year;
                cout << "请输入要分析的月份：";
                cin >> month;
                cin.ignore();
                ledger.analyzeMonth(year, month);
                break;
            }
            case 0:
                cout << "感谢使用个人记账本系统，再见！" << endl;
                return 0;
            default:
                cout << "无效的选择，请重新输入！" << endl;
                break;
        }
        
        cout << "\n按回车键继续...";
        cin.get();
    }
    
    return 0;
}

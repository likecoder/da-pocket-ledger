@echo off
echo 正在编译个人记账本程序...

REM 尝试使用g++编译器
echo 尝试使用g++编译器...
g++ -std=c++11 -o pocket_ledger main.cpp Transaction.cpp LedgerManager.cpp 2>nul
if %ERRORLEVEL% == 0 (
    echo 编译成功！可执行文件为 pocket_ledger.exe
    goto end
)

REM 尝试使用cl编译器
echo g++编译器未找到，尝试使用Microsoft Visual C++编译器...
cl /EHsc /std:c++14 main.cpp Transaction.cpp LedgerManager.cpp /Fe:pocket_ledger.exe 2>nul
if %ERRORLEVEL% == 0 (
    echo 编译成功！可执行文件为 pocket_ledger.exe
    goto end
)

echo 错误：未找到C++编译器！
echo.
echo 请安装以下任一编译器：
echo 1. MinGW-w64 (包含g++)
echo    下载地址: https://www.mingw-w64.org/
echo    安装后确保将bin目录添加到系统PATH环境变量中
echo.
echo 2. Microsoft Visual Studio (包含cl)
echo    下载地址: https://visualstudio.microsoft.com/
echo    安装时选择"使用C++的桌面开发"工作负载
echo.
echo 安装完成后，请重新运行此批处理文件进行编译。

:end
pause
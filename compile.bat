@echo off
echo 正在编译个人记账本程序...

REM 检查是否有g++编译器
where g++ >nul 2>nul
if %ERRORLEVEL% == 0 (
    echo 使用g++编译器...
    g++ -std=c++11 -o pocket_ledger main.cpp Transaction.cpp LedgerManager.cpp
    if %ERRORLEVEL% == 0 (
        echo 编译成功！可执行文件为 pocket_ledger.exe
    ) else (
        echo 编译失败！请检查代码是否有错误。
    )
    goto end
)

REM 检查是否有cl编译器
where cl >nul 2>nul
if %ERRORLEVEL% == 0 (
    echo 使用Microsoft Visual C++编译器...
    cl /EHsc /std:c++14 main.cpp Transaction.cpp LedgerManager.cpp /Fe:pocket_ledger.exe
    if %ERRORLEVEL% == 0 (
        echo 编译成功！可执行文件为 pocket_ledger.exe
    ) else (
        echo 编译失败！请检查代码是否有错误。
    )
    goto end
)

echo 错误：未找到C++编译器！
echo 请安装以下任一编译器：
echo 1. MinGW-w64 (包含g++)
echo 2. Microsoft Visual Studio (包含cl)
echo 3. 或者使用其他C++编译器

:end
pause
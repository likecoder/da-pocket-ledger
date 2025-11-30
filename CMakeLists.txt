cmake_minimum_required(VERSION 3.10)
project(PocketLedger)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加可执行文件
add_executable(pocket_ledger
    main.cpp
    Transaction.cpp
    LedgerManager.cpp
)

# 设置编译选项
if(MSVC)
    set_target_properties(pocket_ledger PROPERTIES
        CXX_EXCEPTIONS ON
        CXX_STANDARD 11
    )
else()
    target_compile_options(pocket_ledger PRIVATE -Wall -Wextra)
endif()
# Makefile for Pocket Ledger

CC = g++
CFLAGS = -std=c++11 -Wall -O2
TARGET = pocket_ledger

# 源文件
SRCS = main.cpp Transaction.cpp LedgerManager.cpp

# 目标文件
OBJS = $(SRCS:.cpp=.o)

# 默认目标
all: $(TARGET)

# 链接目标文件生成可执行文件
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# 编译源文件生成目标文件
.cpp.o:
	$(CC) $(CFLAGS) -c $< -o $@

# 清理目标文件和可执行文件
clean:
	rm -f $(OBJS) $(TARGET)

# 运行程序
run:
	./$(TARGET)

.PHONY: all clean run
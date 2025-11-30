# Makefile for Pocket Ledger Application

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
TARGET = pocket_ledger
SOURCES = main.cpp Transaction.cpp LedgerManager.cpp

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET) *.o

.PHONY: clean
CC = g++
CFLAGS = -std=c++11 -Wall -Wextra
TARGET = pocket_ledger
SOURCES = main.cpp Transaction.cpp LedgerManager.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

.cpp.o:
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJECTS) $(TARGET)

run:
	./$(TARGET)

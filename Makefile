# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -O2 -DNDEBUG
DEBUG_FLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g -DDEBUG

# Файлы
TARGET = lab3
SRCS = main.cpp
HEADERS = expression.cpp tokenizer.cpp parser.cpp evaluator.cpp derivative.cpp

# Цели
all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

debug: $(SRCS) $(HEADERS)
	$(CXX) $(DEBUG_FLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET) *.o

run: $(TARGET)
	./$(TARGET)

# Форматирование кода (требует clang-format)
format:
	clang-format -i *.cpp

.PHONY: all clean debug run format
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2
TARGET = tractor_calculator
BUILD_DIR = build

SRC = src/main.cpp src/CLI.cpp src/Calculator.cpp src/Storage.cpp src/Implement.cpp src/Field.cpp
OBJ = $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(SRC))
INC = -Iinclude

.PHONY: all clean run test

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: src/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: all
	./$(TARGET)

test: all
	@echo "Running basic test..."
	@printf "1\nTest Op\n1\n200\n100\n\n\n\n\n\n1650\n2000\n\n100\n7" | ./$(TARGET) 2>&1 | head -5

clean:
	rm -rf $(BUILD_DIR) $(TARGET) tractor_operations.dat

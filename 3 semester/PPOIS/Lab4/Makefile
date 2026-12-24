CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -Ithird_party
COVFLAGS := --coverage -O0 -g

BUILD_DIR := build
SRCS := src/Product.cpp \
        src/GraphExceptions.cpp

APP_BIN  := $(BUILD_DIR)/lab4_app
TEST_BIN := $(BUILD_DIR)/lab4_tests

.PHONY: all app test coverage clean

all: app test

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

app: $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(SRCS) src/main.cpp -o $(APP_BIN)

test: $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(SRCS) tests/test_lab4.cpp -o $(TEST_BIN)
	./$(TEST_BIN)

coverage: $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(COVFLAGS) $(SRCS) tests/test_lab4.cpp -o $(TEST_BIN)_cov
	./$(TEST_BIN)_cov
	gcov -o $(BUILD_DIR) $(patsubst src/%.cpp,$(TEST_BIN)_cov-%.gcno,$(SRCS)) $(TEST_BIN)_cov-test_lab4.gcno

clean:
	rm -rf $(BUILD_DIR) *.gcov *.gcda *.gcno

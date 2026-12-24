CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -Ithird_party
COVFLAGS := --coverage -O0 -g

BUILD_DIR := build
SRCS := src/LogisticsExceptions.cpp \
        src/GeoAndRouting.cpp \
        src/CargoAndCustoms.cpp \
        src/FleetAndVehicles.cpp \
        src/Warehousing.cpp \
        src/StaffAndMaintenance.cpp \
        src/CustomersAndOrders.cpp \
        src/CustomerServiceAndComms.cpp \
        src/FinanceAndInsurance.cpp \
        src/AnalyticsAndCompany.cpp

APP_BIN  := $(BUILD_DIR)/logistics_app
TEST_BIN := $(BUILD_DIR)/logistics_tests

.PHONY: all app test coverage clean

all: app test

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

app: $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(SRCS) src/main.cpp -o $(APP_BIN)

test: $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(SRCS) tests/test_logistics.cpp -o $(TEST_BIN)
	./$(TEST_BIN)

coverage: $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(COVFLAGS) $(SRCS) tests/test_logistics.cpp -o $(TEST_BIN)_cov
	./$(TEST_BIN)_cov
	gcov -o $(BUILD_DIR) $(patsubst src/%.cpp,$(TEST_BIN)_cov-%.gcno,$(SRCS))

clean:
	rm -rf $(BUILD_DIR) *.gcov *.gcda *.gcno

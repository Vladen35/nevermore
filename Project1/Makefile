CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2

COMMON_SRCS := structures.cpp input_utils.cpp file_manager.cpp accounts_module.cpp students_editor.cpp students_processing.cpp
APP_SRCS := main.cpp menus.cpp $(COMMON_SRCS)
TEST_SRCS := tests/tests.cpp $(COMMON_SRCS)

APP_BIN := kursovaya
TEST_BIN := unit_tests

.PHONY: all test clean

all: $(APP_BIN)

$(APP_BIN): $(APP_SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(TEST_BIN): $(TEST_SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^

test: $(TEST_BIN)
	./$(TEST_BIN)

clean:
	rm -f $(APP_BIN) $(APP_BIN).exe $(TEST_BIN) $(TEST_BIN).exe

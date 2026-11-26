CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -O0 -Iinc

OUT_DIR := out
APP := app
TEST_APP := test_app

.PHONY: all test clean

all: $(APP) $(TEST_APP)

$(OUT_DIR):
	mkdir -p $(OUT_DIR)

$(OUT_DIR)/%.o: src/%.cpp inc/count_ones.hpp | $(OUT_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(APP): $(OUT_DIR)/count_ones.o $(OUT_DIR)/main.o
	$(CXX) $(CXXFLAGS) $^ -o $@

$(TEST_APP): $(OUT_DIR)/count_ones.o $(OUT_DIR)/test.o
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(TEST_APP)
	./$(TEST_APP)

clean:
	rm -rf $(OUT_DIR) $(APP) $(TEST_APP)
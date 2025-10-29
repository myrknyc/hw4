# This is the Makefile responsible for compiling your code
SRC_DIR := src
BUILD_DIR := bin
INCLUDE_DIR := include
TEST_DIR := test

SRCS := $(wildcard $(SRC_DIR)/*.c)
EXES := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%,$(SRCS))

CC := gcc
CFLAGS := -I$(INCLUDE_DIR) -Wall -O2 -std=gnu99
TFLAGS := -lcriterion

.PHONY: all clean

all: setup $(EXES) $(BUILD_DIR)/test_file

setup:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(TEST_DIR).in
	@mkdir -p $(TEST_DIR).out
	@cp -r $(TEST_DIR).in.orig/* $(TEST_DIR).in

$(BUILD_DIR)/%: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR)/test_file: $(TEST_DIR)/student_tests.c $(TEST_DIR)/unit_tests.c
	$(CC) $(CFLAGS) $(TEST_DIR)/student_tests.c $(TEST_DIR)/unit_tests.c -o $@ $(TFLAGS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

test: $(BUILD_DIR)/test_file
	./$(BUILD_DIR)/test_file --full-stats --verbose

clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(TEST_DIR).out
	rm -rf $(TEST_DIR).in

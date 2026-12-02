CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I./lib/argparse -I./lib/sds -I./lib/stb-ds -I./src
LDFLAGS =

SRC_DIR = src
LIB_DIR = lib
BUILD_DIR = build
TARGET = compiler

SRCS = src/main.c
SRCS += src/tests/lexer-tests.c
SRCS += src/lexer/token.c src/lexer/lexer.c

LIB_SRCS = $(shell find $(LIB_DIR) -name '*.c')

OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))
LIB_OBJS = $(patsubst $(LIB_DIR)/%.c, $(BUILD_DIR)/%-lib.o, $(LIB_SRCS))

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS) $(LIB_OBJS)
	@# @printf "\n# gen assembling $<\n"
	$(CC) $^ -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: FOLDER = $(dir $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.c, $<))
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@# @printf "\n# making $(FOLDER)\n"
	mkdir -p $(FOLDER)
	@# @printf "\n# gen compiling $<\n"
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%-lib.o: FOLDER = $(dir $(patsubst $(LIB_DIR)/%.c, $(BUILD_DIR)/%.c, $<))
$(BUILD_DIR)/%-lib.o: $(LIB_DIR)/%.c
	@# @printf "\n# making $(FOLDER)\n"
	mkdir -p $(FOLDER)
	@# @printf "\n# lib compiling $<\n"
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) $(ARGS)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

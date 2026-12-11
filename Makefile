CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -Wswitch-enum -Wcast-align -Wnull-dereference -std=c11 -MMD -MP
CFLAGS += -I./src -I./lib/argparse -I./lib/log -I./lib/sds -I./lib/stb_ds
CFLAGS += -DLOG_USE_COLOR
LDFLAGS =

ifdef RELEASE
	CFLAGS += -O2 -DNDEBUG -flto
	LDFLAGS += -flto
else
	CFLAGS += -g -Og -fno-omit-frame-pointer
endif

SRC_DIR = src
LIB_DIR = lib
BUILD_DIR = build
TARGET = compiler

SRCS = src/main.c src/read.c
SRCS += src/tests/lexer-tests.c
SRCS += src/lexer/token.c src/lexer/lexer.c
SRCS += src/parser/ast.c src/parser/scope.c src/parser/parser.c
SRCS += src/parser/rec_descent/rec_descent.c

LIB_SRCS = $(shell find $(LIB_DIR) -name '*.c')

OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))
LIB_OBJS = $(patsubst $(LIB_DIR)/%.c, $(BUILD_DIR)/%-lib.o, $(LIB_SRCS))
DEPS = $(OBJS:.o=.d) $(LIB_OBJS:.o=.d)

BUILD_DIRS = $(sort $(dir $(OBJS) $(LIB_OBJS)))

.PHONY: all clean run
.DELETE_ON_ERROR:

all: $(TARGET)

$(TARGET): $(OBJS) $(LIB_OBJS)
	@# @printf "\n# gen assembling $<\n"
	$(CC) $^ -o $@ $(LDFLAGS)

$(BUILD_DIRS):
	mkdir -p $@

$(OBJS) $(LIB_OBJS): | $(BUILD_DIRS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@# @printf "\n# gen compiling $<\n"
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%-lib.o: $(LIB_DIR)/%.c
	@# @printf "\n# lib compiling $<\n"
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) $(ARGS)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

-include $(DEPS)

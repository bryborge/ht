CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -g -I.
SANFLAGS = -fsanitize=address,undefined
LDFLAGS = -lcmocka

BIN_DIR = bin
OBJ_DIR = obj
SRC_DIR = src

TARGET = ${BIN_DIR}/tablestats
TESTS = $(patsubst test/%.c,$(BIN_DIR)/%,$(wildcard test/test_*.c))

.PHONY: all clean test

all: $(TARGET)

test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done

$(BIN_DIR)/test_%: test/test_%.c $(SRC_DIR)/ht.c | $(BIN_DIR)
	$(CC) $(CFLAGS) $(SANFLAGS) $^ -o $@ $(LDFLAGS)

$(TARGET): $(OBJ_DIR)/tablestats.o $(OBJ_DIR)/ht.o | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

${BIN_DIR} ${OBJ_DIR}:
	@mkdir -p $@

clean:
	rm -rf ${BIN_DIR} ${OBJ_DIR}

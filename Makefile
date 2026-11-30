CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -g -I.
SANFLAGS = -fsanitize=address,undefined

BIN_DIR = bin
OBJ_DIR = obj
SRC_DIR = src

TARGET = ${BIN_DIR}/tablestats

.PHONY: clean

all: $(TARGET)

$(BIN_DIR)/%: $(OBJ_DIR)/ht.o | $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(TARGET): $(OBJ_DIR)/tablestats.o $(OBJ_DIR)/ht.o | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

${BIN_DIR} ${OBJ_DIR}:
	@mkdir -p $@

clean:
	rm -rf ${BIN_DIR} ${OBJ_DIR}

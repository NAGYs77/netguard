CC := gcc
CFLAGS := -std=c17 -Wall -Wextra -Werror -g -Iinclude

BUILD_DIR := build
SRC_DIR := src

DECODERS_OBJ := $(BUILD_DIR)/decoders.o

.PHONY: all clean check-decoders

all: check-decoders

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(DECODERS_OBJ): $(SRC_DIR)/decoders.c include/decoders.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

check-decoders: $(DECODERS_OBJ)
	@echo "Compilation de decoders.c réussie."

clean:
	rm -rf $(BUILD_DIR)

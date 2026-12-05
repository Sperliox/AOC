CC = gcc
CFLAGS = -Wall -Wextra -Werror -Wpedantic -std=gnu11 -O3 -g	 -I../lib
LDFLAGS = -lm -lglpk

SRC_DIR = src
BIN_DIR = bin
ENTREE_DIR = entree

LIB_SRC = $(wildcard ../lib/*.c)

DAYS := $(shell seq 1 25)

%:
	@mkdir -p $(BIN_DIR)
	@$(CC) $(CFLAGS) $(SRC_DIR)/day$@.c $(LIB_SRC) -o $(BIN_DIR)/day$@ $(LDFLAGS)
	@./$(BIN_DIR)/day$@

all:
	@for i in $(DAYS); do \
		if [ -f $(SRC_DIR)/day$$i.c ]; then \
			echo "Jour $$i :"; \
			$(MAKE) --no-print-directory $$i; \
			echo ""; \
		fi; \
	done

valgrind:
	@if [ -d $(BIN_DIR) ] && [ "$$(ls -A $(BIN_DIR))" ]; then \
		for exe in $(BIN_DIR)/*; do \
			if [ -x "$$exe" ]; then \
				echo "$$exe"; \
				valgrind --leak-check=full --show-leak-kinds=all ./$$exe; \
			fi; \
		done; \
	fi

clean:
	@rm -rf $(BIN_DIR)
	@rm -f ../lib/*.o
	@rm -rf vgcore*


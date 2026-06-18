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

clean:
	@rm -rf $(BIN_DIR)
	@rm -f ../lib/*.o

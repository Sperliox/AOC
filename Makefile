CC = gcc
CFLAGS = -Wall -Werror -Wpedantic -O3 -g -I../lib
LDFLAGS = -lm -lglpk

SRC_DIR = src
BIN_DIR = bin
ENTREE_DIR = entree

LIB_SRC = $(wildcard ../lib/*.c)
LIB_OBJ = $(LIB_SRC:.c=.o)

all:
	@for dir in Advent_of_code_20*/; do \
		if [ -f "$$dir/Makefile" ]; then \
			echo "=== $$dir ==="; \
			$(MAKE) --no-print-directory -C "$$dir" all; \
			echo ""; \
		fi; \
	done

clean:
	@find . -type d -name "$(BIN_DIR)" -exec rm -rf {} +
	@find . -type f -name "*.o" -delete
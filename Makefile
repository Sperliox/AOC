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


%:
	@$(MAKE) file YEAR=$@

file:
	@if [ ! -d "$(AOC_DIR)" ]; then \
		echo "Erreur: dossier $(AOC_DIR) introuvable"; \
		exit 1; \
	fi
	@if [ ! -f "$(COOKIE_FILE)" ]; then \
		echo "Erreur: fichier $(COOKIE_FILE) manquant (cookie session AoC)"; \
		exit 1; \
	fi
	@cd $(AOC_DIR) && mkdir -p entree
	@SESSION=$$(cat $(COOKIE_FILE)); \
	cd $(AOC_DIR) && \
	for i in $$(seq 1 25); do \
		echo "Downloading day $$i..."; \
		curl -s --fail -b "session=$$SESSION" \
		"https://adventofcode.com/$(YEAR)/day/$$i/input" \
		-o "entree/docday$$i.txt" || echo "Day $$i failed"; \
		sleep 1; \
	done

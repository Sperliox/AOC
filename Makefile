CC = gcc
CFLAGS = -Wall -Werror -Wpedantic -O3 -g -I../lib
LDFLAGS = -lm -lglpk

SRC_DIR = src
BIN_DIR = bin
ENTREE_DIR = entree

# Cookie de session AoC (a mettre a la racine, a ne pas commit)
COOKIE_FILE = .session

# Annees autorisees (incluses)
YEAR_MIN = 2015
YEAR_MAX = 2026

# Dossier de l'annee courante (YEAR est passe par la regle %)
AOC_DIR = Advent_of_code_$(YEAR)

LIB_SRC = $(wildcard ../lib/*.c)
LIB_OBJ = $(LIB_SRC:.c=.o)

.PHONY: all clean file

# Empeche la regle % de s'appliquer au Makefile lui-meme
Makefile: ;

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
	@if ! echo "$(YEAR)" | grep -Eq '^[0-9]{4}$$' \
		|| [ "$(YEAR)" -lt $(YEAR_MIN) ] \
		|| [ "$(YEAR)" -gt $(YEAR_MAX) ]; then \
		echo "Erreur: annee '$(YEAR)' invalide (entre $(YEAR_MIN) et $(YEAR_MAX) inclus)"; \
		exit 1; \
	fi
	@if [ ! -d "$(AOC_DIR)" ]; then \
		echo "Creation du dossier $(AOC_DIR)"; \
		mkdir -p "$(AOC_DIR)"; \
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

# Advent of Code – My Solutions in C

This repository contains my solutions to the [Advent of Code](https://adventofcode.com/) puzzles, 
the annual Advent calendar of programming challenges created by Eric Wastl.

## Progress
| Year | Days solved        | Details |
|------|--------------------|---------|
| 2020 | 1 to 19            | Days 1 to 19 |
| 2021 | 1 to 7             | Days 1 to 7 |
| 2022 | 1 to 6             | Days 1 to 6 |
| 2024 | 1 to 11            | Days 1 to 11 |
| 2025 | 1 to 12 (except 6) | All days except day 6 |
| 2026 | 1 to 10             | In Progress |

## Repository structure

```
.
├── Makefile                # Root Makefile: download inputs, build everything, clean
├── .session                # AoC session cookie (not committed, see .gitignore)
├── Advent_of_code_2020/    # Days 1 to 19
├── Advent_of_code_2021/    # Days 1 to 7
├── Advent_of_code_2022/    # Days 1 to 6
├── Advent_of_code_2024/    # Days 1 to 11
├── Advent_of_code_2025/    # Days 1 to 12 (except 6)
├── Advent_of_code_2026/    # In Progress
└── lib/                    # My personal libraries
```

Each year folder has the same layout:

```
Advent_of_code_20XX/
├── Makefile     # Year Makefile: build and run a day, run all, valgrind, clean
├── src/         # Sources: day1.c, day2.c, ...
├── bin/         # Compiled binaries (generated)
└── entree/      # Puzzle inputs (docday1.txt, docday2.txt, ...)
```

## Root Makefile

The root `Makefile` handles everything that is shared between years.

### Prerequisites

- `gcc`, `make`, `curl`
- `valgrind` (optional, for memory checks)
- The GLPK library (`-lglpk`) and the math library (`-lm`)
- A file `.session` at the root containing your Advent of Code session
  cookie (the value of the `session` cookie once logged in on adventofcode.com).
  **Never commit this file.**

### Commands

| Command | Description |
|---------|-------------|
| `make` or `make all` | Goes through every `Advent_of_code_20*/` folder and runs `make all` in each one that has its own `Makefile`. |
| `make clean` | Removes every `bin/` directory and every `.o` file in the repository. |
| `make <year>` (e.g. `make 2025`) | Prepares a year: creates the folder if needed and downloads the 25 puzzle inputs. |
| `make file YEAR=<year>` | Same as `make <year>`, the explicit form that `make <year>` calls internally. |

### What `make <year>` does

1. Checks that the year is a 4-digit number between `YEAR_MIN` (2015) and
   `YEAR_MAX` (2026), otherwise it stops with an error.
2. Creates the folder `Advent_of_code_<year>` if it does not exist.
3. Checks that `.session` exists.
4. Creates the `entree/` folder inside the year folder.
5. Downloads the inputs of days 1 to 25 with `curl` into
   `entree/docday<N>.txt`, waiting 1 second between each request
   to avoid hammering the server. Days that are not unlocked yet simply
   print `Day N failed`.

## Year Makefiles

Each `Advent_of_code_20XX/` folder has its own `Makefile`. Run the commands
below from inside the year folder (e.g. `cd Advent_of_code_2025`).

### Commands

| Command | Description |
|---------|-------------|
| `make <N>` (e.g. `make 5`) | Compiles `src/dayN.c` together with every `.c` file of `../lib/` into `bin/dayN`, then runs it. |
| `make all` | Runs `make N` for every day from 1 to 25 whose `src/dayN.c` exists, printing `Jour N :` before each one. |
| `make valgrind` | Runs every executable found in `bin/` under Valgrind (`--leak-check=full --show-leak-kinds=all`). Binaries must have been built beforehand. |
| `make clean` | Removes the `bin/` folder and the `.o` files of `../lib/`. |
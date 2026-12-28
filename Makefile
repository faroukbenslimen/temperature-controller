.RECIPEPREFIX = >
CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -Isrc
SRC = $(filter-out src/main.c,$(wildcard src/*.c))

all: bin/controleur

bin/controleur: $(wildcard src/*.c) src/common.h
> @if not exist bin mkdir bin
> $(CC) $(CFLAGS) $(wildcard src/*.c) -o $@

test: bin/test_controller

bin/test_controller: $(SRC) tests/test_controller.c src/common.h
> @if not exist bin mkdir bin
> $(CC) $(CFLAGS) $(SRC) tests/test_controller.c -o $@

clean:
> @if exist bin rmdir /s /q bin

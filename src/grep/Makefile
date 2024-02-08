CC = gcc
CFLAGS = -Wall -Werror -Wextra

rebuild: clean clang build test

all:
	rebuild

build:
	$(CC) $(CFLAGS) s21_grep.c -o s21_grep

clang:
	clang-format -i *.?

test:
	sh test_func_grep.sh
	python3 test.py

clean:
	rm -rf s21_grep

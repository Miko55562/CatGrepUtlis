CC = gcc
CFLAGS = -Wall -Werror -Wextra

rebuild: clean s21_grep test

all:
	rebuild

s21_grep:
	$(CC) $(CFLAGS) s21_grep.c -o s21_grep

test:
	sh test_func_grep.sh
	python3 test.py

clean:
	rm -rf s21_grep

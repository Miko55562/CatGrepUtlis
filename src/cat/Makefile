CC = gcc
CFLAGS = -Wall -Werror -Wextra

rebuild: clean build test

all:
	rebuild

build:
	$(CC) $(CFLAGS) s21_cat.h s21_cat.c -o s21_cat
	chmod +x s21_cat

clang:
	clang-format -i *.?

test:
	python3 test.py

clean:
	rm -rf s21_cat

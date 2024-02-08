CC = gcc
CFLAGS = -Wall -Werror -Wextra

rebuild: clean s21_cat test

all:
	rebuild

s21_cat:
	$(CC) $(CFLAGS) s21_cat.h s21_cat.c -o s21_cat
	chmod +x s21_cat

test:
	python3 test.py

clean:
	rm -rf s21_cat

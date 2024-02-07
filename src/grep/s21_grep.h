#ifndef S21_GREP_H
#define S21_GREP_H

#include <ctype.h>
#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int e, i, v, c, l, n, h, s, f, o;
  char *pattern;
  int regex_flag;
  int too_files;
  int mal;
} options;

void parser(int argc, char **argv, options *settings);
void flag_f(options *arg, char *path);
void add_pattern(options *arg, char *pattern);
void progressFile(options settings, char *path, regex_t *reg);
void output(options *arg, int argc, char **argv);
void output_line(char *line, int n, int *);
void output_flags(options settings, int argc, char **argv);
void print_match(options arg, regex_t *reg, char *line);
#endif  // S21_GREP_H
#ifndef S21_CAT_H
#define S21_CAT_H

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int verbose_flag;
  int b;
  int e;
  int n;
  int s;
  int t;
  int v;
} options;

void handler(char **, int, options *);

void parser(int argc, char **argv, options *settings);

#endif  // S21_CAT_H
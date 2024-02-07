#include "s21_grep.h"

int main(int argc, char **argv) {
  options arg = {0};

  if (argc > 2) {
  parser(argc, argv, &arg);

  output(&arg, argc, argv);
  }
  else printf("usage: s21_grep [-cefhilnosv] [-e pattern] [-f file] [pattern] [file ...]\n");

  exit(0);
}

void parser(int argc, char **argv, options *arg) {
  arg->pattern = NULL;

  while (1) {
    char c = getopt_long(argc, argv, "e:ivclnhsf:o", 0, 0);

    if (c == -1) break;

    switch (c) {
      case 'e':
        arg->e = 1;
        add_pattern(arg, optarg);
        break;

      case 'i':
        arg->i = 1;
        arg->regex_flag |= REG_ICASE;
        break;

      case 'v':
        arg->v = 1;
        break;

      case 'c':
        arg->c = 1;
        break;

      case 'l':
        arg->l = 1;
        break;

      case 'n':
        arg->n = 1;
        break;

      case 'h':
        arg->h = 1;
        break;

      case 's':
        arg->s = 1;
        break;

      case 'f':
        arg->f = 1;
        flag_f(arg, optarg);
        break;

      case 'o':
        arg->o = 1;
        break;

      case '?':
        break;

      default:
        break;
    }
  }
  if (arg->pattern == NULL) {
    arg->pattern = argv[optind++];
  }

  if (argc - optind == 1) {
    arg->h = 1;
  }
}

void flag_f(options *arg, char *path) {
  FILE *f = fopen(path, "r");
  if (f == NULL) {
    if (!arg->s) perror(path);
    exit(1);
  }

  char *line = NULL;
  size_t memlen = 0;
  int read = 0;
  read = getline(&line, &memlen, f);
  while (read != -1) {
    if (line[read - 1] == '\n') line[read - 1] = '\0';
    add_pattern(arg, line);
    read = getline(&line, &memlen, f);
  }

  free(line);
  fclose(f);
}

void add_pattern(options *arg, char *pattern) {
  if (arg->pattern != 0)
    strcat(arg->pattern, "|");
  else {
    arg->pattern = malloc(sizeof(char));
    arg->mal = 1;
  }
  strcat(arg->pattern, pattern);
}

void progressFile(options arg, char *path, regex_t *reg) {
  FILE *f = fopen(path, "r");
  if (f == NULL) {
    if (!arg.s) perror(path);
    exit(1);
  }
  char *line = NULL;
  int read = 0;
  size_t memlen = 0;
  read = getline(&line, &memlen, f);
  int len_count = 1;
  int count = 0;
  int flag_last_char = 0;

  while (read != -1) {
    int result = regexec(reg, line, 0, NULL, 0);

    if (!arg.c && !arg.l && !arg.h && arg.v && line[0] == '\n')
      printf("%s:", path);
    if (arg.v && strcmp(arg.pattern, ".") == 0 && line[0] == '\n') {
      count++;
      if (arg.n && !arg.l && !arg.c) printf("%d:", len_count);
      if (!arg.c && !arg.l && line[0] == '\n')
        output_line(line, read, &flag_last_char);
    }

    if ((result == 0 && !arg.v) || (arg.v && result != 0)) {
      if (!arg.c && !arg.l && !arg.h && line[0] != '\n') printf("%s:", path);
      if (strcmp(arg.pattern, ".") == 0 && line[0] != '\n') count++;
      if (!(strcmp(arg.pattern, ".") == 0)) count++;
      if (!arg.c && !arg.l) {
        if (arg.n && !(strcmp(arg.pattern, ".") == 0)) printf("%d:", len_count);
        if (arg.n && strcmp(arg.pattern, ".") == 0 && line[0] != '\n')
          printf("%d:", len_count);
      }
      if (!arg.v && !arg.c && !arg.l && arg.o) print_match(arg, reg, line);
      if (!arg.c && !arg.l && !(!arg.v && arg.o) &&
          !(strcmp(arg.pattern, ".") == 0 && line[0] == '\n'))
        output_line(line, read, &flag_last_char);
    }
    read = getline(&line, &memlen, f);
    len_count++;
  }

  if (arg.too_files && arg.c && !arg.h) printf("%s:", path);

  if (arg.c && !arg.l) printf("%d\n", count);
  if (arg.c && arg.l && count > 0) printf("1\n%s\n", path);
  if (arg.c && arg.l && count == 0) printf("0\n");
  if (!arg.c && arg.l && count > 0) printf("%s\n", path);

  if (!arg.c && !arg.l && !(!arg.v && arg.o) && (!flag_last_char) && count > 0)
    printf("\n");

  free(line);
  fclose(f);
}

void output(options *arg, int argc, char **argv) {
  regex_t re;
  int error = regcomp(&re, arg->pattern, REG_EXTENDED | arg->regex_flag);
  if (error) {
    printf("Error");
  }
  if (argc - optind != 1) arg->too_files = 1;
  for (int i = optind; i < argc; i++) {
    progressFile(*arg, argv[i], &re);
  }

  regfree(&re);
}

void output_line(char *line, int n, int *flag_last_char) {
  for (int i = 0; i < n; i++) {
    putchar(line[i]);
  }
  if (line[n - 1] == '\n') {
    *flag_last_char = 1;
  } else
    *flag_last_char = 0;
}

void print_match(options arg, regex_t *reg, char *line) {
  regmatch_t match;
  int offset = 0;
  while (1) {
    int result = regexec(reg, line + offset, 1, &match, 0);

    if (result != 0) break;

    for (int i = match.rm_so; i < match.rm_eo; i++) {
      if (strcmp(arg.pattern, ".") != 0 || line[offset + i] != '\n')
        putchar(line[offset + i]);
    }
    if (strcmp(arg.pattern, ".") != 0 || line[offset] != '\n') putchar('\n');
    offset += match.rm_eo;
  }
}

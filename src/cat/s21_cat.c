#include "s21_cat.h"

void cook_cat(options *, FILE *);

int main(int argc, char **argv) {
  options settings = {0};

  parser(argc, argv, &settings);

  if (optind > 0) {
    FILE *fptr;

    for (; optind < argc; optind++) {
      fptr = fopen(argv[optind], "r");
      if (fptr == NULL) {
        printf("Cannot open file \n");
        exit(0);
      }

      cook_cat(&settings, fptr);
    }
  } else {
    printf("dont have optind");
  }

  exit(0);
}

void parser(int argc, char **argv, options *settings) {
  while (1) {
    static struct option long_options[] = {
        {"show-ends", no_argument, 0, 'e'},
        {"number-nonblank", no_argument, 0, 'b'},
        {"number", no_argument, 0, 'n'},
        {"squeeze-blank", no_argument, 0, 's'},
        {"showtb", no_argument, 0, 't'},
        {"visible", no_argument, 0, 'v'},
        {"E", no_argument, 0, 'E'},
        {"T", no_argument, 0, 'T'}};

    int option_index = 0;

    char c = getopt_long(argc, argv, "benstuv", long_options, &option_index);

    if (c == -1) break;

    switch (c) {
      case 0:
        if (long_options[option_index].flag != 0) break;
        printf("option %s", long_options[option_index].name);
        if (optarg) printf(" with arg %s", optarg);
        printf("\n");
        break;

      case 'b':
        settings->b = 1;
        break;

      case 'e':
        settings->e = settings->v = 1;
        break;

      case 'n':
        settings->n = 1;
        break;

      case 's':
        settings->s = 1;
        break;

      case 't':
        settings->t = settings->v = 1;
        break;

      case 'v':
        settings->v = 1;
        break;

      case 'T':
        settings->t = 1;
        break;

      case 'E':
        settings->e = 1;
        break;

      case '?':
        break;

      default:
        printf("?? getopt returned character code 0%o ??\n", c);
    }
  }
  argv += optind;
}

void cook_cat(options *settings, FILE *fptr) {
  int newLine = 0;
  int counterB = 0;
  int counterS = 0;
  int emptyLine = 0;

  for (char sym = '0'; (sym = getc(fptr)) != EOF;) {
    emptyLine = 0;
    if (settings->s && counterS == 0 && sym == '\n') {
      counterS += 1;
    } else if (counterS != 0 && sym == '\n') {
      counterS += 1;
      emptyLine = 1;
    } else if (counterS > 1 && sym != '\n') {
      counterS = 0;
      settings->e ? printf("$\n") : printf("\n");
      if (settings->n != 0) printf("%6d\t", settings->n++);
    } else {
      counterS = 0;
    }
    if (settings->n != 0 || settings->b != 0) {
      if (newLine == 1 && !(newLine = 0)) printf("%6d\t", settings->n++);
      if (settings->n == 1) printf("%6d\t", settings->n++);
      if (settings->b == 1) printf("%6d\t", settings->b++);
      if (sym == '\n' && settings->n != 0 && emptyLine == 0) newLine = 1;
      if (sym == '\n' && settings->b != 0) counterB += 1;
      if (sym != '\n' && counterB != 0 && counterS == 0)
        if (!(counterB = 0)) printf("%6d\t", settings->b++);
    }
    if (sym == '\n' && settings->e && emptyLine == 0) printf("$");
    if (settings->v) {
      if (sym < 32 && sym != 9 && sym != 10)
        if (sym += 64) printf("^");
      if (sym == 127)
        if ((sym = '?')) printf("^");
    }
    if (settings->t && sym == '\t')
      if ((sym = 'I')) printf("^");
    if (emptyLine == 0) printf("%c", sym);
  }
  if (counterS > 1) printf("\n");
  fclose(fptr);
}

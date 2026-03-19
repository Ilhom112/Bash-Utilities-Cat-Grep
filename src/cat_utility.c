#include <stdio.h>

typedef struct {
  int n;
  int b;
  int E;
  int s;
  int T;
  int v;
} Flags;

void parse_flags(char *arg, Flags *flags) {
  for (int i = 1; arg[i] != '\0'; i++) {
    switch (arg[i]) {
      case 'n':
        flags->n = 1;
        break;

      case 'b':
        flags->b = 1;
        break;

      case 'E':
        flags->E = 1;
        break;

      case 's':
        flags->s = 1;
        break;

      case 'T':
        flags->T = 1;
        break;

      case 'v':
        flags->v = 1;
        break;

      case 'A':
        flags->v = 1;
        flags->E = 1;
        flags->T = 1;
        break;

      case 'e':
        flags->v = 1;
        flags->E = 1;
        break;

      case 't':
        flags->v = 1;
        flags->T = 1;
        break;
    }
  }

  if (flags->b) flags->n = 0;
}

void process_file(FILE *file, Flags flags) {
  int c;
  int line = 1;
  int start = 1;
  int newline_count = 0;

  while ((c = fgetc(file)) != EOF) {
    if (flags.s) {
      if (c == '\n') {
        newline_count++;
        if (newline_count > 2) continue;
      } else {
        newline_count = 0;
      }
    }

    if (start) {
      if (flags.b) {
        if (c != '\n') printf("%6d\t", line++);
      } else if (flags.n) {
        printf("%6d\t", line++);
      }
      start = 0;
    }

    if (flags.T && c == '\t') {
      printf("^I");
      continue;
    }

    if (flags.v) {
      if (c >= 128) {
        printf("M-");
        c -= 128;
      }

      if (c < 32 && c != '\n' && c != '\t') {
        putchar('^');
        putchar(c + 64);
        continue;
      }

      if (c == 127) {
        printf("^?");
        continue;
      }
    }

    if (flags.E && c == '\n') {
      printf("$\n");
      start = 1;
      continue;
    }

    putchar(c);

    if (c == '\n') start = 1;
  }
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: ./cat [OPTION] [FILE]\n");
    return 1;
  }

  Flags flags = {0};
  char *filename;

  if (argv[1][0] == '-') {
    parse_flags(argv[1], &flags);

    if (argc < 3) {
      printf("Usage: ./cat [OPTION] [FILE]\n");
      return 1;
    }

    filename = argv[2];
  } else {
    filename = argv[1];
  }

  FILE *file = fopen(filename, "r");

  if (!file) {
    printf("cat: %s: No such file or directory\n", filename);
    return 1;
  }

  process_file(file, flags);

  fclose(file);

  return 0;
}
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int e;
  int f;
  int i;
  int v;
  int c;
  int l;
  int n;
  int h;
  int s;
  int o;
} Flags;

void print_usage() {
  printf("Usage: grep [OPTION]... PATTERNS [FILE]...\n");
  printf("[OPTION]:\n");
  printf("1. -e flag - pattern\n");
  printf("2. -f file_name.txt flag - pattern from file\n");
  printf("3. -i flag  - ignore uppercases-lowercases\n");
  printf("4. -v flag - show not matches\n");
  printf("5. -c flag  - show number matched lines\n");
  printf("6. -l flag - show only name of files\n");
  printf("7. -n flag - show line number with matchings\n");
  printf("8. -h flag - without file names\n");
  printf("9. -s flag - silent mode\n");
  printf("10. -o flag - only word not whole line\n");
}

void parse_flags(int argc, char **argv, Flags *flags, char **pattern,
                 char **pattern_file) {
  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      for (int j = 1; argv[i][j]; j++) {
        switch (argv[i][j]) {
          case 'e':
            flags->e = 1;
            *pattern = argv[++i];
            break;
          case 'f':
            flags->f = 1;
            *pattern_file = argv[++i];
            break;
          case 'i':
            flags->i = 1;
            break;
          case 'v':
            flags->v = 1;
            break;
          case 'c':
            flags->c = 1;
            break;
          case 'l':
            flags->l = 1;
            break;
          case 'n':
            flags->n = 1;
            break;
          case 'h':
            flags->h = 1;
            break;
          case 's':
            flags->s = 1;
            break;
          case 'o':
            flags->o = 1;
            break;
        }
      }
    }
  }
}

void load_patterns_from_file(char *filename, char *buffer) {
  FILE *fp = fopen(filename, "r");
  if (!fp) return;

  char line[256];
  buffer[0] = '\0';

  while (fgets(line, sizeof(line), fp)) {
    line[strcspn(line, "\n")] = 0;
    strcat(buffer, line);
    strcat(buffer, "|");
  }

  fclose(fp);
}

void process_file(char *filename, regex_t *regex, Flags flags,
                  int show_filename) {
  FILE *fp = fopen(filename, "r");

  if (!fp) {
    if (!flags.s) perror(filename);
    return;
  }

  char line[1024];
  int line_number = 1;
  int match_count = 0;

  while (fgets(line, sizeof(line), fp)) {
    int match = regexec(regex, line, 0, NULL, 0) == 0;

    if (flags.v) match = !match;

    if (match) {
      match_count++;

      if (flags.l) {
        printf("%s\n", filename);
        fclose(fp);
        return;
      }

      if (!flags.c) {
        if (show_filename && !flags.h) printf("%s:", filename);

        if (flags.n) printf("%d:", line_number);

        if (flags.o) {
          regmatch_t pmatch;
          char *ptr = line;

          while (regexec(regex, ptr, 1, &pmatch, 0) == 0) {
            int len = pmatch.rm_eo - pmatch.rm_so;
            printf("%.*s\n", len, ptr + pmatch.rm_so);
            ptr += pmatch.rm_eo;
          }
        } else {
          printf("%s", line);
        }
      }
    }

    line_number++;
  }

  if (flags.c) {
    if (show_filename && !flags.h) printf("%s:", filename);
    printf("%d\n", match_count);
  }

  fclose(fp);
}

int main(int argc, char **argv) {
  int file_start = 1;

  if (argc == 1) {
    print_usage();
    return 0;
  }

  Flags flags = {0};
  char *pattern = NULL;
  char *pattern_file = NULL;

  parse_flags(argc, argv, &flags, &pattern, &pattern_file);

  char pattern_buffer[1024] = "";

  if (flags.f && pattern_file) {
    load_patterns_from_file(pattern_file, pattern_buffer);
    pattern = pattern_buffer;
  }

  if (!pattern) {
    while (file_start < argc && argv[file_start][0] == '-') {
      file_start++;
    }

    if (file_start < argc) {
      pattern = argv[file_start++];
    }
  }

  int regex_flags = REG_EXTENDED;
  if (flags.i) regex_flags |= REG_ICASE;

  regex_t regex;
  regcomp(&regex, pattern, regex_flags);

  for (int i = file_start; i < argc; i++) {
    process_file(argv[i], &regex, flags, argc - file_start > 1);
  }

  regfree(&regex);
  return 0;
}

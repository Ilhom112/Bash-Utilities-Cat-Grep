CC=gcc
CFLAGS=-std=c11 -Wall -Wextra

cat:
	$(CC) $(CFLAGS) src/cat_utility.c -o cat
	
grep:
	$(CC) $(CFLAGS) src/grep_utility.c -o grep


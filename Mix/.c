#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_HISTORY 50
#define LINE_LEN    64

/* Stores a text record of every calculation made this session */
static char history[MAX_HISTORY][LINE_LEN];
static int  history_count = 0;

/* Recursive factorial. unsigned long long holds up to 20! (about 2.4e18);
   21! overflows 64 bits, so the menu caps input at 20. */
unsigned long long factorial(int n) {
    if (n <= 1) return 1ULL;
    return (unsigned long long)n * factorial(n - 1);
}

/* Recursive greatest common divisor (Euclid's algorithm) */
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

/* Keeps asking until the user enters a whole number within [min, max] */
int read_int(const char *prompt, int min, int max) {
    char buf[32];
    char *end;

    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof buf, stdin) == NULL) {
            exit(0);                          /* end of input (Ctrl+D / Ctrl+Z) */
        }

        /* If the line didn't fit in buf, discard the rest of it */
        size_t len = strlen(buf);
        int too_long = (len > 0 && buf[len - 1] != '\n' && !feof(stdin));
        if (too_long) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
        }

        if (!too_long) {
            errno = 0;
            long v = strtol(buf, &end, 10);
            if (end != buf && errno == 0) {
                while (*end == ' ' || *end == '\t') end++;   /* allow trailing spaces */
                if ((*end == '\n' || *end == '\0') && v >= min && v <= max) {
                    return (int)v;
                }
            }
        }
        printf("  Invalid input. Enter a whole number from %d to %d.\n", min, max);
    }
}

void add_history(const char *line) {
    if (history_count < MAX_HISTORY) {
        snprintf(history[history_count++], LINE_LEN, "%s", line);
    } else {
        printf("  (history is full, this result was not saved)\n");
    }
}

void show_history(void) {
    if (history_count == 0) {
        printf("  No calculations yet.\n");
        return;
    }
    for (int i = 0; i < history_count; i++) {
        printf("  %d. %s\n", i + 1, history[i]);
    }
}

int main(void) {
    int running = 1;
    char line[LINE_LEN];

    while (running) {
        printf("\n=== Math Toolkit ===\n");
        printf("1. Factorial\n");
        printf("2. Greatest common divisor\n");
        printf("3. Show history\n");
        printf("4. Quit\n");

        switch (read_int("Choose an option: ", 1, 4)) {
            case 1: {
                int n = read_int("Enter n (0-20): ", 0, 20);
                snprintf(line, sizeof line, "%d! = %llu", n, factorial(n));
                printf("  %s\n", line);
                add_history(line);
                break;
            }
            case 2: {
                int a = read_int("Enter first number (1-100000): ", 1, 100000);
                int b = read_int("Enter second number (1-100000): ", 1, 100000);
                snprintf(line, sizeof line, "gcd(%d, %d) = %d", a, b, gcd(a, b));
                printf("  %s\n", line);
                add_history(line);
                break;
            }
            case 3:
                show_history();
                break;
            case 4:
                running = 0;
                printf("Goodbye!\n");
                break;
        }
    }
    return 0;
}

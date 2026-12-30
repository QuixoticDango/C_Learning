#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

int main(void) {
    char input[100];

    while (fgets(input, sizeof(input), stdin) != NULL) {
        char *end;
        errno = 0;
        long value = strtol(input, &end, 10);
        if (!(*end == '\n' || *end == '\0') || end == input) {
            printf("not a whole number\n");
        } else if (errno == ERANGE) {
            printf("out of range\n");
        } else {
            printf("%ld\n", value);
        }
    }
    return 0;
}
#include <stdio.h>

int main(void) {
    char input[10];
    int idx = 0;
    while (fgets(input, sizeof(input), stdin) != NULL) {
        printf("%d: %s", idx + 1, input);
        idx++;
    }
    return 0;
}
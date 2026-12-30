#include <stdio.h>

int main(void) {
    int sizes[5] = {4, 8, 15, -1, 3};
    for (int i = 0; i < 5; i++) {
        printf("%d\n", sizes[i]);
    }
    return 0;
}
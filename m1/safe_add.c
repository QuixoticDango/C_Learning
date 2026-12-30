#include <stdbool.h>
#include <stdio.h>
#include <limits.h>

bool is_safe(int a, int b) {
    int limit;
    if (a >= 0) {
        limit = INT_MAX - a;
        return b <= limit;
    } else {
        limit = INT_MIN - a;
        return b >= limit;
    }
}

int main(void) {
    printf("result: %d\n", is_safe(2, 3));
    printf("result: %d\n", is_safe(INT_MAX, 0));
    printf("result: %d\n", is_safe(INT_MAX, 1));
    printf("result: %d\n", is_safe(INT_MIN, -1));
    printf("result: %d\n", is_safe(INT_MIN, INT_MAX));
    printf("result: %d\n", is_safe(0, INT_MAX));
    printf("result: %d\n", is_safe(1, INT_MAX));
    printf("result: %d\n", is_safe(-1, INT_MIN));
    printf("result: %d\n", is_safe(INT_MIN, INT_MIN));
    printf("result: %d\n", is_safe(INT_MAX, INT_MAX));
    printf("result: %d\n", is_safe(-1, INT_MIN + 1));
    return 0;
}
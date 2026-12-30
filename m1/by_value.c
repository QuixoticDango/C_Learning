#include <stdio.h>
#include <stdbool.h>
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

void add_ten(int a) {
    int original_val = a;
    if (is_safe(10, a)) {
        a += 10;
        printf("%d + 10 = %d\n", original_val, a);
    } else {
        printf("10 cannot be safely added to a = %d without integer overflow.\n", a);
    }
}

int ret_ten(int a) {
    if (is_safe(10, a)) {
        return a + 10;
    }
    return 0;
}

int main(void) {
    int x = 5;
    add_ten(x);
    printf("From main, x = %d\n", x);
    x = ret_ten(x);
    printf("From main after ret_ten, x = %d\n", x);
    return 0;
}
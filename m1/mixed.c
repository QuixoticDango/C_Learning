#include <stdio.h>
#include <limits.h>

int main(void) {
    int sign = -1;
    unsigned int unsign = 1;
    if (sign < unsign) {
        printf("%d is less than %u\n", sign, unsign);
    }
    else {
        printf("%d is not less than %u\n", sign, unsign);
        printf("%d became %u\n", sign, (unsigned int)sign);
        printf("max unsigned int: %u\n", UINT_MAX);
    }
    return 0;
}
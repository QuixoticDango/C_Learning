#include <stdio.h>
#include <limits.h>

int main(void) {
    unsigned int count = UINT_MAX;
    count += 1;
    printf("Unsigned int max plus 1: %u\n", count);
    unsigned int zero = 0;
    zero -= 1;
    printf("Unsigned zero minus 1: %u\n", zero);
    int max_int = INT_MAX;
    max_int += 1;
    printf("Maximum int plus 1: %d\n", max_int);
    return 0;
}
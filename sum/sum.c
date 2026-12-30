#include <stdio.h>

int main(void) {
    int sum = 0;
    const int max = 5;
    for (int i=1; i <= max; i++) {
        sum += i;
    }
    printf("The sum is %d\n", sum);
    return 0;
}
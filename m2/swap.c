#include <stdio.h>

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
    printf("Inside function: a points to = %p, b points to = %p\n", (void *)a, (void *)b);
    printf("a itself lives at %p\n", (void *)&a);
}

int main(void)
{
    int x = 3;
    int y = 7;
    printf("Before all swaps: address of x = %p, address of y = %p\n", (void *)&x, (void *)&y);
    printf("x = %d, y = %d\n", x, y);
    swap(&x, &y);
    printf("After first swap: address of x = %p, address of y = %p\n", (void *)&x, (void *)&y);
    printf("x = %d, y = %d\n", x, y);
    swap(&x, &x);
    printf("After final swap: address of x = %p, address of y = %p\n", (void *)&x, (void *)&y);
    printf("x = %d, y = %d\n", x, y);
    return 0;
}
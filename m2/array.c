#include <stdio.h>
#include <assert.h>

int sum(int *arr, size_t len) {
    int sum = 0;
    for (size_t i = 0; i < len; i++) {
        sum += arr[i];
    }
    return sum;
}

int sum_p(int *arr, size_t len) {
    int sum = 0;
    int *p = arr;
    int *final = p + len;
    while (p != final) {
        sum += *p;
        p++;
    }
    return sum;
}

void run_tests(void) {
    int arr[5] = {4, 8, 15, -1, 3};
    assert(sum(arr, sizeof(arr) / sizeof(arr[0])) == 29);
    assert(sum_p(arr, sizeof(arr) / sizeof(arr[0])) == 29);
    assert(sum(arr, 3) == 27);
    assert(sum_p(arr, 3) == 27);
    int arr_2[1] = {5,};
    assert(sum(arr_2, sizeof(arr_2) / sizeof(arr_2[0])) == 5);
    assert(sum_p(arr_2, sizeof(arr_2) / sizeof(arr_2[0])) == 5);
    assert(sum(arr_2, 0) == 0);
    assert(sum_p(arr_2, 0) == 0);
}

int main(void) {
    run_tests();
    int sizes[5] = {4, 8, 15, -1, 3};
    printf("%zu\n", sizeof(sizes));
    printf("%d\n", sum(sizes, 0));
}
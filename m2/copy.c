#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>

void unsafe_copy(const char *source, char *dest) {
    while (*source != '\0') {
        *dest = *source;
        dest++;
        source++;
    }
    *dest = '\0';
}

bool safe_copy(const char *source, char *dest, size_t dest_size) {
    size_t source_len = strlen(source);
    if (dest_size < source_len + 1) {
        return false;
    }
    while (*source != '\0') {
        *dest = *source;
        dest++;
        source++;
    }
    *dest = '\0';
    return true;
}

void run_tests(void) {
    char dest[10];
    bool was_copied = safe_copy("hi", dest, sizeof(dest));
    assert(was_copied && strcmp("hi", dest) == 0);
    char dest_1[6];
    was_copied = safe_copy("hello", dest_1, sizeof(dest_1));
    assert(was_copied && strcmp("hello", dest_1) == 0);
    char dest_2[5] = "fake";
    was_copied = safe_copy("hello", dest_2, sizeof(dest_2));
    assert(!was_copied && strcmp("fake", dest_2) == 0);
    char dest_3[1];
    was_copied = safe_copy("", dest_3, sizeof(dest_3));
    assert(was_copied && strcmp("", dest_3) == 0);
}

int main(void) {
    run_tests();
    // char small[4];
    // unsafe_copy("hello", small);
    return 0;
}
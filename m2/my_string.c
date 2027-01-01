#include <stdio.h>
#include <assert.h>
#include <stdbool.h>

size_t my_strlen(const char *text) {
    size_t count = 0;
    while (*text != '\0') {
        count++;
        text++;
    }
    return count;
}

int my_strcmp(const char *text1, const char *text2) {
    while (!(*text1 == '\0' && *text2 == '\0')) {
        unsigned char ch1 = (unsigned char)*text1;
        unsigned char ch2 = (unsigned char)*text2;
        if (ch1 != ch2) {
            return ch1 - ch2;
        }
        text1++;
        text2++;
    }
    return 0;
}

char *my_strchr(const char *text, char ch) {
    while (true) {
        if (*text == ch) {
            return (char *)text;
        }
        if (*text == '\0') {
            return NULL;
        }
        text++;
    }
}

bool my_strcat(char *dest, const char *source, size_t dest_size) {
    size_t dest_len = my_strlen(dest);
    size_t source_len = my_strlen(source);
    if (dest_size < dest_len + source_len + 1) {
        return false;
    }
    dest += dest_len;
    while (*source != '\0') {
        *dest = *source;
        dest++;
        source++;
    }
    *dest = '\0';
    return true;
}

void run_tests(void) {
    assert(my_strlen("hello") == 5);
    assert(my_strlen("") == 0);
    assert(my_strcmp("car", "car") == 0);
    assert(my_strcmp("apple", "banana") < 0);
    assert(my_strcmp("banana", "apple") > 0);
    assert(my_strcmp("car", "cart") < 0);
    assert(my_strcmp("cart", "car") > 0);
    assert(my_strcmp("", "") == 0);
    assert(my_strcmp("é", "z") > 0);
    char word[] = "banana";
    assert(my_strchr(word, 'n') == &word[2]);
    assert(my_strchr(word, 'z') == NULL);
    assert(my_strchr(word, '\0') == &word[6]);
    char word1[7] = "foo";
    bool successful_concat = my_strcat(word1, "bar", sizeof(word1));
    assert(successful_concat);
    assert(my_strcmp("foobar", word1) == 0);
    char word2[6] = "foo";
    successful_concat = my_strcat(word2, "bar", sizeof(word2));
    assert(!successful_concat);
    assert(my_strcmp("foo", word2) == 0);
    char word3[4] = "foo";
    successful_concat = my_strcat(word3, "", sizeof(word3));
    assert(successful_concat);
    assert(my_strcmp("foo", word3) == 0);
}

int main(void) {
    run_tests();
    return 0;
}
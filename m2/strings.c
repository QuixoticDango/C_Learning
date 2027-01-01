#include <assert.h>
#include <string.h>
#include <stdio.h>

int chr_count(const char *text, char ch)
{
    int count = 0;
    while (*text != '\0')
    {
        if (*text == ch)
        {
            count++;
        }
        text++;
    }
    return count;
}

void replace(char *text, char old_ch, char new_ch)
{
    while (*text != '\0')
    {
        if (*text == old_ch)
        {
            *text = new_ch;
        }
        text++;
    }
}

void run_tests(void)
{
    assert(chr_count("banana", 'a') == 3);
    assert(chr_count("banana", 'z') == 0);
    assert(chr_count("", 'a') == 0);
    char word[] = "banana";
    replace(word, 'a', 'o');
    assert(strcmp(word, "bonono") == 0);
    char word_2[] = "banana";
    replace(word_2, 'z', 'o');
    assert(strcmp(word_2, "banana") == 0);
}

int main(void)
{
    run_tests();
    return 0;
}
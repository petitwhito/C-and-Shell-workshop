#include "../my_strstr.h"

#include <stddef.h>
#include <stdio.h>

static int failures = 0;
static int checks = 0;

static void expect(const char *haystack, const char *needle, int expected)
{
    checks++;
    int got = my_strstr(haystack, needle);
    if (got != expected)
    {
        failures++;
        printf("FAIL my_strstr(%s, %s): got %d, expected %d\n",
               haystack ? haystack : "(null)",
               needle ? needle : "(null)", got, expected);
        fflush(stdout);
    }
}

int main(void)
{
    /* Régressions : le dernier caractère de l'aiguille doit être comparé. */
    expect("ab", "ac", -1);
    expect("hello", "hellx", -1);
    expect("aaaa", "aaab", -1);
    expect("abcabd", "abd", 3);

    /* Cas nominaux et bords. */
    expect("hello world", "world", 6);
    expect("hello", "hello", 0);
    expect("hello", "h", 0);
    expect("hello", "o", 4);
    expect("hello", "x", -1);
    expect("ab", "abc", -1);
    expect("", "a", -1);
    expect("hello", "", 0);
    expect("", "", 0);
    expect("hello", NULL, 0);
    expect(NULL, "a", -1);
    expect("aabaaab", "aaab", 3);

    if (failures)
    {
        printf("test_my_strstr: %d/%d checks failed\n", failures, checks);
        return 1;
    }
    printf("test_my_strstr: OK (%d checks)\n", checks);
    return 0;
}

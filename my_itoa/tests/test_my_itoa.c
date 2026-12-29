#include "../my_itoa.h"

#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

static int checks = 0;
static int failures = 0;

static void expect(int value, const char *want)
{
    char buf[32];

    checks++;
    memset(buf, '#', sizeof(buf));
    char *got = my_itoa(value, buf);
    if (got != buf || strcmp(buf, want) != 0)
    {
        failures++;
        printf("FAIL my_itoa(%d): got \"%s\", want \"%s\"\n", value, buf,
               want);
        fflush(stdout);
    }
}

int main(void)
{
    /* Nominal cases and digit-count boundaries. */
    expect(0, "0");
    expect(1, "1");
    expect(9, "9");
    expect(10, "10");
    expect(42, "42");
    expect(100, "100");
    expect(123456, "123456");
    expect(1000000, "1000000");
    expect(-1, "-1");
    expect(-9, "-9");
    expect(-10, "-10");
    expect(-42, "-42");
    expect(-100, "-100");
    expect(-123456, "-123456");
    expect(-1000000, "-1000000");

    /* Extremes: negating INT_MIN overflows a signed int, so the
    ** magnitude must be computed in unsigned arithmetic. */
    expect(INT_MAX, "2147483647");
    expect(INT_MIN, "-2147483648");
    expect(INT_MIN + 1, "-2147483647");

    /* A NULL destination is rejected instead of dereferenced. */
    checks++;
    if (my_itoa(42, NULL) != NULL)
    {
        failures++;
        printf("FAIL my_itoa(42, NULL): want NULL\n");
    }

    if (failures)
    {
        printf("test_my_itoa: %d/%d checks failed\n", failures, checks);
        return 1;
    }
    printf("test_my_itoa: OK (%d checks)\n", checks);
    return 0;
}

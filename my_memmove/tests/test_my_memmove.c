#include "../my_memmove.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

static int checks = 0;
static int failures = 0;

static void expect_str(const char *label, const char *got, const char *want)
{
    checks++;
    if (strcmp(got, want) != 0)
    {
        failures++;
        printf("FAIL %s: got \"%s\", want \"%s\"\n", label, got, want);
    }
}

static void expect_ptr(const char *label, const void *got, const void *want)
{
    checks++;
    if (got != want)
    {
        failures++;
        printf("FAIL %s: wrong return pointer\n", label);
    }
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    /* Non-overlapping copy and return value. */
    char dst[16] = "...............";
    expect_ptr("return dest", my_memmove(dst, "hello", 6), dst);
    expect_str("non-overlapping", dst, "hello");

    /* Overlap, dest > src, first bytes descending ('7' <= '9'):
       the original copied forwards and smeared the source. */
    char right_desc[] = "9876543210";
    my_memmove(right_desc + 2, right_desc, 6);
    expect_str("overlap right, descending", right_desc, "9898765410");

    /* Overlap, dest < src, first bytes descending ('9' > '7'):
       the original copied backwards and smeared the source. */
    char left_desc[] = "9876543210";
    my_memmove(left_desc, left_desc + 2, 6);
    expect_str("overlap left, descending", left_desc, "7654323210");

    /* Overlaps where the byte comparison happened to pick the
       right direction must keep working. */
    char right_asc[] = "0123456789";
    my_memmove(right_asc + 2, right_asc, 6);
    expect_str("overlap right, ascending", right_asc, "0101234589");

    char left_asc[] = "0123456789";
    my_memmove(left_asc, left_asc + 2, 6);
    expect_str("overlap left, ascending", left_asc, "2345676789");

    /* Same pointer, single byte, embedded zero bytes. */
    char same[] = "abc";
    expect_ptr("same pointer return", my_memmove(same, same, 3), same);
    expect_str("same pointer", same, "abc");

    char one[] = "xy";
    my_memmove(one, one + 1, 1);
    expect_str("one byte", one, "yy");

    unsigned char bin_dst[4] = { 9, 9, 9, 9 };
    const unsigned char bin_src[4] = { 0, 1, 0, 255 };
    my_memmove(bin_dst, bin_src, 4);
    checks++;
    if (memcmp(bin_dst, bin_src, 4) != 0)
    {
        failures++;
        printf("FAIL binary bytes with zeros\n");
    }

    /* n == 0 must not dereference anything. */
    char untouched[] = "keep";
    expect_ptr("n=0 return", my_memmove(untouched, "XXXX", 0), untouched);
    expect_str("n=0 untouched", untouched, "keep");
    expect_ptr("n=0 NULL/NULL", my_memmove(NULL, NULL, 0), NULL);

    if (failures != 0)
    {
        printf("test_my_memmove: %d/%d checks failed\n", failures, checks);
        return 1;
    }
    printf("test_my_memmove: OK (%d checks)\n", checks);
    return 0;
}

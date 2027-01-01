/*
** Regression tests for heap/pop.c.
**
** pop() must move the LAST element (array[size - 1]) to the root before
** shrinking the heap. The original code used array[size] instead: one
** slot past the last element. That lost the real last element, injected
** a stale/uninitialised value into the heap, and read/wrote out of
** bounds whenever size == capacity (e.g. 8 elements in a fresh heap).
**
** Standalone harness, no framework:
**   gcc -std=c99 -Wall -Wextra -Werror -Wvla -pedantic -g \
**       -fsanitize=address,undefined -Iheap \
**       heap/create.c heap/add.c heap/pop.c heap/del.c heap/print.c \
**       heap/tests/test_heap.c -o /tmp/test_heap && /tmp/test_heap
*/

#include <stdio.h>
#include <stdlib.h>

#include "heap.h"

static int checks;
static int failures;

#define CHECK(cond, ...)                                                       \
    do                                                                         \
    {                                                                          \
        checks++;                                                              \
        if (!(cond))                                                           \
        {                                                                      \
            failures++;                                                        \
            printf("FAIL %s:%d: ", __FILE__, __LINE__);                        \
            printf(__VA_ARGS__);                                               \
            printf("\n");                                                      \
            fflush(stdout);                                                    \
        }                                                                      \
    } while (0)

/* Add every value, then pop them all and expect exactly `expected`. */
static void check_pop_sequence(const int *values, const int *expected,
                               size_t n, const char *label)
{
    struct heap *h = create_heap();
    CHECK(h != NULL, "%s: create_heap returned NULL", label);
    if (!h)
        return;
    for (size_t i = 0; i < n; i++)
        add(h, values[i]);
    CHECK(h->size == n, "%s: size after adds is %zu, want %zu", label,
          h->size, n);
    for (size_t i = 0; i < n; i++)
    {
        int got = pop(h);
        CHECK(got == expected[i], "%s: pop #%zu got %d, want %d", label, i,
              got, expected[i]);
    }
    CHECK(h->size == 0, "%s: size after pops is %zu, want 0", label, h->size);
    delete_heap(h);
}

int main(void)
{
    /* Single element. */
    {
        const int values[] = { 42 };
        const int expected[] = { 42 };
        check_pop_sequence(values, expected, 1, "single");
    }

    /* Two elements: the smaller one must survive the first pop. */
    {
        const int values[] = { 10, 20 };
        const int expected[] = { 20, 10 };
        check_pop_sequence(values, expected, 2, "two");
    }

    /* Seven elements (below the initial capacity of 8): pops must come
    ** out in strictly descending order, nothing lost, nothing invented. */
    {
        const int values[] = { 5, 1, 9, 3, 7, 2, 8 };
        const int expected[] = { 9, 8, 7, 5, 3, 2, 1 };
        check_pop_sequence(values, expected, 7, "seven");
    }

    /* Duplicates and negatives. */
    {
        const int values[] = { -5, 0, -5, 100, 100 };
        const int expected[] = { 100, 100, 0, -5, -5 };
        check_pop_sequence(values, expected, 5, "duplicates-negatives");
    }

    /* Interleaved add/pop, then reuse after draining. */
    {
        struct heap *h = create_heap();
        CHECK(h != NULL, "interleaved: create_heap returned NULL");
        if (h)
        {
            add(h, 3);
            add(h, 1);
            add(h, 4);
            CHECK(pop(h) == 4, "interleaved: first pop");
            add(h, 10);
            add(h, 2);
            CHECK(pop(h) == 10, "interleaved: second pop");
            CHECK(pop(h) == 3, "interleaved: third pop");
            CHECK(pop(h) == 2, "interleaved: fourth pop");
            CHECK(pop(h) == 1, "interleaved: fifth pop");
            CHECK(h->size == 0, "interleaved: drained");
            add(h, -7);
            CHECK(pop(h) == -7, "interleaved: reuse after drain");
            delete_heap(h);
        }
    }

    /* 100 deterministic pseudo-random values: pops must be
    ** non-increasing and preserve the multiset (same count and sum). */
    {
        struct heap *h = create_heap();
        CHECK(h != NULL, "large: create_heap returned NULL");
        if (h)
        {
            long sum_in = 0;
            long sum_out = 0;
            int previous = 0;
            unsigned state = 12345u;
            for (int i = 0; i < 100; i++)
            {
                state = state * 1103515245u + 12345u;
                int v = (int)((state >> 16) % 2001u) - 1000;
                add(h, v);
                sum_in += v;
            }
            CHECK(h->size == 100, "large: size is %zu, want 100", h->size);
            for (int i = 0; i < 100; i++)
            {
                int got = pop(h);
                if (i > 0)
                    CHECK(got <= previous,
                          "large: pop #%d got %d after %d (not descending)",
                          i, got, previous);
                previous = got;
                sum_out += got;
            }
            CHECK(sum_out == sum_in, "large: sum out %ld, want %ld", sum_out,
                  sum_in);
            CHECK(h->size == 0, "large: drained");
            delete_heap(h);
        }
    }

    /* Boundary: exactly the initial capacity (8). On the original code
    ** the first pop reads/writes array[8], one int past the allocation
    ** (heap-buffer-overflow under ASan). Kept last so the functional
    ** failures above are reported before that abort. */
    {
        const int values[] = { 5, 1, 9, 3, 7, 2, 8, 4 };
        const int expected[] = { 9, 8, 7, 5, 4, 3, 2, 1 };
        check_pop_sequence(values, expected, 8, "full-capacity-8");
    }

    /* Boundary after growth: 16 elements fill the doubled capacity. */
    {
        int values[16];
        int expected[16];
        for (int i = 0; i < 16; i++)
        {
            values[i] = (i * 7) % 16; /* a permutation of 0..15 */
            expected[i] = 15 - i;
        }
        check_pop_sequence(values, expected, 16, "full-capacity-16");
    }

    if (failures)
    {
        printf("test_heap: FAIL (%d failures / %d checks)\n", failures,
               checks);
        return EXIT_FAILURE;
    }
    printf("test_heap: OK (%d checks)\n", checks);
    return EXIT_SUCCESS;
}

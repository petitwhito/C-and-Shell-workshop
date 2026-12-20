#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "vector.h"

/*
** Regression test: vector_reset(v, n) must allocate room for n ints,
** matching the capacity it advertises. The previous implementation
** always reallocated a single int, so appending more than one element
** after a reset wrote past the heap allocation.
**
** Build from the repository root:
**   gcc -std=c99 -Wall -Wextra -Werror -Wvla -pedantic -g \
**       -fsanitize=address,undefined -Ivector \
**       vector/add.c vector/delete.c vector/tests/test_vector_reset.c \
**       -o /tmp/test_vector_reset
*/
int main(void)
{
    struct vector *v = vector_init(2);
    assert(v != NULL);
    assert(vector_append(v, 42) == v);

    /* Reset to a larger capacity, then fill it completely. */
    assert(vector_reset(v, 8) == v);
    assert(v->size == 0);
    assert(v->capacity == 8);
    for (int i = 0; i < 8; i++)
        assert(vector_append(v, i * 10) == v);
    assert(v->size == 8);
    for (int i = 0; i < 8; i++)
        assert(v->data[i] == i * 10);

    /* Reset to zero: no allocation, no capacity, still usable after. */
    assert(vector_reset(v, 0) == v);
    assert(v->size == 0);
    assert(v->capacity == 0);
    assert(v->data == NULL);
    assert(vector_reset(v, 4) == v);
    for (int i = 0; i < 4; i++)
        assert(vector_append(v, i + 1) == v);
    assert(v->size == 4);
    assert(v->data[3] == 4);

    /* A capacity whose byte size would overflow size_t is rejected
    ** and leaves the vector unchanged. */
    assert(vector_reset(v, SIZE_MAX / sizeof(int) + 1) == NULL);
    assert(v->size == 4);
    assert(v->capacity == 4);
    assert(v->data[3] == 4);

    assert(vector_reset(NULL, 4) == NULL);

    vector_destroy(v);
    printf("test_vector_reset: OK\n");
    return 0;
}

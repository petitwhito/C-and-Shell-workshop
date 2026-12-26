/*
** Regression tests: NULL contract of vector.h and zero-capacity vectors.
**
** Build and run from the repository root:
**   gcc -std=c99 -Wall -Wextra -Werror -Wvla -pedantic -g \
**       -fsanitize=address,undefined -Ivector \
**       vector/add.c vector/delete.c \
**       vector/tests/test_vector_null_zero.c -o /tmp/test_vector_null_zero
**   /tmp/test_vector_null_zero
*/
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "../vector.h"

static int failures = 0;
static int checks = 0;

#define CHECK(cond)                                                     \
    do                                                                  \
    {                                                                   \
        checks++;                                                       \
        if (!(cond))                                                    \
        {                                                               \
            failures++;                                                 \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);      \
        }                                                               \
    } while (0)

int main(void)
{
    struct vector *v;

    /* Header contract: destroy(NULL) does nothing, print(NULL)
    ** displays "\n" (the blank line below), resize(NULL, n) fails. */
    vector_destroy(NULL);
    vector_print(NULL);
    CHECK(vector_resize(NULL, 4) == NULL);

    /* A zero-capacity vector is valid and grows on append. */
    v = vector_init(0);
    CHECK(v != NULL);
    CHECK(v != NULL && v->size == 0 && v->capacity == 0);
    CHECK(vector_append(v, 10) == v);
    CHECK(vector_append(v, 20) == v);
    CHECK(vector_append(v, 30) == v);
    CHECK(v->size == 3 && v->capacity >= 3);
    CHECK(v->data[0] == 10 && v->data[1] == 20 && v->data[2] == 30);
    vector_destroy(v);

    /* Insert into an empty zero-capacity vector, then at the head. */
    v = vector_init(0);
    CHECK(v != NULL);
    CHECK(vector_insert(v, 0, 7) == v);
    CHECK(vector_insert(v, 0, 5) == v);
    CHECK(v->size == 2 && v->data[0] == 5 && v->data[1] == 7);
    vector_destroy(v);

    /* Resize to 0 empties the vector, which stays usable. */
    v = vector_init(4);
    CHECK(v != NULL);
    CHECK(vector_append(v, 1) == v);
    CHECK(vector_resize(v, 0) == v);
    CHECK(v->size == 0 && v->capacity == 0 && v->data == NULL);
    CHECK(vector_append(v, 2) == v);
    CHECK(v->size == 1 && v->data[0] == 2);

    /* Overflowing capacities are rejected without touching the vector. */
    CHECK(vector_resize(v, SIZE_MAX) == NULL);
    CHECK(v->size == 1 && v->data[0] == 2);
    vector_destroy(v);
    CHECK(vector_init(SIZE_MAX) == NULL);

    if (failures != 0)
    {
        printf("test_vector_null_zero: %d/%d checks FAILED\n",
               failures, checks);
        return EXIT_FAILURE;
    }
    printf("test_vector_null_zero: OK (%d checks)\n", checks);
    return EXIT_SUCCESS;
}

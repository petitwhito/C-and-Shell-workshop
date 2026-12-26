#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "vector.h"

/*
** Grow the capacity (0 -> 1, otherwise doubled).
** Returns 0 without modifying the vector if the new size would
** overflow size_t or if realloc fails, 1 on success.
*/
int double_capacity(struct vector *v)
{
    size_t new_capacity;
    int *new_data;

    if (v->capacity > SIZE_MAX / 2)
        return 0;
    new_capacity = v->capacity == 0 ? 1 : v->capacity * 2;
    if (new_capacity > SIZE_MAX / sizeof(int))
        return 0;
    new_data = realloc(v->data, new_capacity * sizeof(int));
    if (!new_data)
        return 0;
    v->data = new_data;
    v->capacity = new_capacity;
    return 1;
}

struct vector *vector_init(size_t n)
{
    struct vector *vector;
    vector = malloc(sizeof(struct vector));
    if (vector == NULL)
    {
        return NULL;
    }
    if (n > SIZE_MAX / sizeof(int))
    {
        free(vector);
        return NULL;
    }
    vector->capacity = n;
    vector->size = 0;
    /* A zero-capacity vector is valid: data stays NULL until the
    ** first append/insert grows it. malloc(0) may return NULL,
    ** which must not be mistaken for an allocation failure. */
    vector->data = n == 0 ? NULL : malloc(n * sizeof(int));
    if (n != 0 && !vector->data)
    {
        free(vector);
        return NULL;
    }
    return vector;
}

struct vector *vector_resize(struct vector *v, size_t n)
{
    int *new_data;

    if (!v || n > SIZE_MAX / sizeof(int))
        return NULL;
    if (n == v->capacity)
        return v;
    if (n == 0)
    {
        free(v->data);
        v->data = NULL;
        v->capacity = 0;
        v->size = 0;
        return v;
    }
    new_data = realloc(v->data, n * sizeof(int));
    if (!new_data)
        return NULL;
    v->data = new_data;
    v->capacity = n;
    if (n < v->size)
        v->size = n;
    return v;
}

struct vector *vector_append(struct vector *v, int elt)
{
    if (!v)
        return NULL;
    if (v->size == v->capacity && !double_capacity(v))
        return NULL;
    v->data[v->size] = elt;
    v->size++;
    return v;
}

void vector_print(const struct vector *v)
{
    if (!v)
    {
        printf("\n");
        return;
    }
    for (size_t i = 0; i < v->size; i++)
    {
        if (i + 1 == v->size)
            printf("%d", v->data[i]);
        else
            printf("%d,", v->data[i]);
    }
    printf("\n");
}

struct vector *vector_insert(struct vector *v, size_t i, int elt)
{
    if (!v || v->size < i)
        return NULL;
    if (v->size == v->capacity && !double_capacity(v))
        return NULL;
    if (i <= v->size)
    {
        v->size++;
        for (size_t j = v->size - 1; j > i; j--)
            v->data[j] = v->data[j - 1];
        v->data[i] = elt;
    }
    return v;
}

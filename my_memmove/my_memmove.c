#include "my_memmove.h"

#include <stddef.h>
#include <stdint.h>

void *my_memmove(void *dest, const void *src, size_t n)
{
    const unsigned char *copy_source = src;
    unsigned char *copy_dest = dest;

    if (n == 0 || dest == src)
        return dest;
    if (!dest || !src)
        return dest;

    /*
     * The copy direction must depend on the addresses, not on the
     * byte values: when the ranges overlap, copying towards the
     * overlap would overwrite source bytes before reading them.
     * Comparing through uintptr_t also covers unrelated objects,
     * where a relational comparison of the pointers is undefined.
     */
    if ((uintptr_t)copy_dest < (uintptr_t)copy_source)
    {
        for (size_t i = 0; i < n; i++)
            copy_dest[i] = copy_source[i];
    }
    else
    {
        for (size_t i = n; i >= 1; i--)
            copy_dest[i - 1] = copy_source[i - 1];
    }

    return copy_dest;
}

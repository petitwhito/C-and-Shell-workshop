#include "my_strstr.h"

#include <stddef.h>

int my_strstr(const char *haystack, const char *needle)
{
    if (!needle || needle[0] == '\0')
        return 0;

    if (!haystack)
        return -1;

    for (int i = 0; haystack[i]; i++)
    {
        int j = 0;
        while (needle[j] && haystack[i + j] == needle[j])
            j++;

        if (!needle[j])
            return i;
    }
    return -1;
}

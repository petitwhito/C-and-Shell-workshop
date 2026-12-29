#include "my_itoa.h"

char *throw(char *s)
{
    s[0] = '0';
    s[1] = '\0';
    return s;
}

char *my_itoa(int value, char *s)
{
    if (!s)
        return NULL;

    if (value == 0)
    {
        return throw(s);
    }

    int i = 0;
    int sign = 0;
    unsigned int magnitude;
    if (value < 0)
    {
        s[0] = '-';
        i++;
        sign = 1;
        /* Negating INT_MIN would overflow a signed int; compute the
        ** magnitude in unsigned arithmetic, where it always fits. */
        magnitude = 0u - (unsigned int)value;
    }
    else
    {
        magnitude = (unsigned int)value;
    }
    while (magnitude != 0)
    {
        unsigned int r = magnitude % 10;
        s[i] = (char)(r + '0');
        i++;
        magnitude = magnitude / 10;
    }
    int j = i - 1;
    if (sign)
    {
        for (int k = 1; k <= i / 2; k++)
        {
            char temp = s[k];
            s[k] = s[j];
            s[j] = temp;
            j--;
        }
    }
    else
    {
        for (int k = 0; k < i / 2; k++)
        {
            char temp = s[k];
            s[k] = s[j];
            s[j] = temp;
            j--;
        }
    }
    s[i] = '\0';
    return s;
}

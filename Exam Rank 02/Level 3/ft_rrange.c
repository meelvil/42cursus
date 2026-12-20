#include <stdlib.h>
#include <stdio.h>

int *ft_rrange(int start, int end)
{
    int i;
    int size;
    int *tab;

    if (start >= end)
        size = start - end;
    else if (start < end)
        size = end - start;
    tab = malloc(sizeof(int) * (size + 1));
    if (!tab)
        return (NULL);
    i = 0;
    if (start < end)
    {
        while (i < size + 1)
        {
            tab[i] = end - i;;
            i++;
        }
    }
    else if (start >= end)
    {
        while (i < size + 1)
        {
            tab[i] = end + i;
            i++;
        }
    }
    return (tab);
}

// int main(void)
// {
//     int start = 14;
//     int end = 1;
//     int size = abs(end - start) + 1;
//     int *tab = ft_rrange(start, end);
//     int i = 0;

//     if (!tab)
//         return (1);
//     while (i < size)
//     {
//         printf("%d\n", tab[i]);
//         i++;
//     }
//     free(tab);
//     return (0);
// }

#include <stdlib.h>
#include <stdio.h>

int *ft_range(int start, int end)
{
    int *tab;
    int i;
    int size;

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
            tab[i] = start + i;
            i++;
        }
    }
    else if (start >= end)
    {
        while (i < size + 1)
        {
            tab[i] = start - i;
            i++;
        }
    }
    return (tab);
}

// int main(void)
// {
//     int start = 1;
//     int end = 14;
//     int size = abs(end - start) + 1;
//     int *tab = ft_range(start, end);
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

#include <stdio.h>

// The function returns the largest number found in the array.

int	max(int *tab, unsigned int len)
{
    unsigned int i;
    int max;

    i = 0;
    max = 0;
    while (i < len)
    {
        if (tab[i] > max)
            max = tab[i];
        i++;
    }
    return (max);
}

// int main(void)
// {
//     int tab[] = {1, 8, 5, 4, 9, 2, 7, 3};
//     printf("%d\n", max(tab, 8));
// }
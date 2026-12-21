#include <stdio.h>

int digits(int nbr)
{
    int i;

    i = 0;
    if (nbr < 0)
    {
        nbr = -nbr;
        i++;
    }
    if (nbr < 10)
        i++;
    if (nbr >= 10)
    {
        while (nbr > 0)
        {
            nbr /= 10;
            i++;
        }
    }
    return (i);
}

char *ft_itoa(int nbr)
{
    char *res;
    int i;

    i = 0;
    res = malloc(sizeof(char) * (digits(nbr) + 1));
    if (!res)
        return (NULL);
    res[i] = '\0';
    return (res);
}

int main(void)
{
    printf("%d\n", digits(-10));
}

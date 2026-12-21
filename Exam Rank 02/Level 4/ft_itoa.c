#include <stdio.h>
#include <stdlib.h>

int digits(long int n)
{
    int i;

    i = 0;
    if (n < 0)
    {
        n = -n;
        i++;
    }
    while (n > 0)
    {
        i++;
        n /= 10;
    }
    return (i);
}

char *ft_itoa(int nbr)
{
    long int n;
    int i;
    char *output;

    n = nbr;
    i = digits(n);
    output = malloc(sizeof(char) * (i + 1));
    if (!output)
        return (NULL);
    output[i--] = '\0';
    if (n < 0)
    {
        output[0] = '-';
        n = -n;
    }
    if (n == 0)
    {
        output[0] = '0';
        return (output);
    }
    while (n > 0)
    {
        output[i] = n % 10 + '0';
        n /= 10;
        i--;
    }
    return (output);
}

// int main(void)
// {
//     printf("%s\n", ft_itoa(-123));
// }

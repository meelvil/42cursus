#include <stdio.h>

// Reproduce the behavior of the function strcmp (man strcmp).

int    ft_strcmp(char *s1, char *s2)
{
    int i;

    i = 0;
    while (s1[i] && s2[i])
    {
        if (s1[i] - s2[i] != 0)
            return (s1[i] - s2[i]);
        i++;
    }
    return (s1[i] - s2[i]);
}

// int main(int argc, char *argv[])
// {
//     if (argc == 3)
//         printf("%d\n", ft_strcmp(argv[1], argv[2]));
//     return (0);
// }
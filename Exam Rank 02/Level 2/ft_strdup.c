#include <stdlib.h>
#include <stdio.h>

// Reproduce the behavior of the function strdup (man strdup).

int ft_strlen(char *str)
{
    int i;

    i = 0;
    while (str[i])
        i++;
    return (i);
}

char *ft_strdup(char *src)
{
    char *output;
    int i;

    i = 0;
    output = malloc(sizeof(char) *(ft_strlen(src) + 1));
    if (!output)
        return (NULL);
    while (src[i])
    {
        output[i] = src[i];
        i++;
    }
    output[i] = '\0';
    return (output);
}

int main(void)
{
    printf("%s\n", ft_strdup("Melvil"));
}
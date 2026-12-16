#include <unistd.h>
#include <stdlib.h>

// Write a program that takes a single string in snake_case format
// and converts it into a string in lowerCamelCase format.

char to_upper(char c)
{
    return (c -= 32);
}

int count_dash(char *str)
{
    int i;
    int count;

    i = 0;
    count = 0;
    while (str[i])
    {
        if (str[i] == '_')
            count++;
        i++;
    }
    return (count);
}

int ft_strlen_putstr(char *str, int quiet)
{
    int i;

    i = 0;
    while (str[i])
    {
        if (!quiet)
            write(1, &str[i], 1);
        i++;
    }
    return (i);
}

char *to_camel(char *str)
{
    int i;
    int j;
    char *output;

    i = 0;
    j = 0;
    output = malloc(sizeof(char) * (ft_strlen_putstr(str, 1) - count_dash(str)));
    if (!output)
        return (NULL);
    while (str[i])
    {
        if (str[i] == '_')
            output[j] = to_upper(str[++i]);
        else
            output[j] = str[i];
        j++;
        i++;
    }
    output[j] = '\0';
    return (output);
}

int main(int argc, char **argv)
{
    char *output;

    if (argc == 2)
        output = to_camel(argv[1]);
    ft_strlen_putstr(output, 0);
    return (0);
}


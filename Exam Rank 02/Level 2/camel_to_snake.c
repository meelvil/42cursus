#include <unistd.h>
#include <stdlib.h>

// Write a program that takes a single string in lowerCamelCase format
// and converts it into a string in snake_case format.

// A lowerCamelCase string is a string where each word begins with a capital letter
// except for the first one.

// A snake_case string is a string where each word is in lower case, separated by
// an underscore "_".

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

void count_cap(char *str, int *count)
{
    int i;

    i = 0;
    while (str[i])
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
            count++;
        i++;
    }
}

void to_lower(char *str)
{
    int i;

    i = 0;
    while (str[i])
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
            str[i] += 32;
        i++;
    }
}

char *to_snake(char *str)
{
    int i;
    int j;
    char *snake;
    char temp;
    int count;

    i = 0;
    j = 0;
    count = 0;
    count_cap(str, &count);
    snake = malloc(sizeof(char) * ((ft_strlen_putstr(str, 1) + count) + 1));
    if (!snake)
        return (NULL);
    while (str[i])
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
        {
            temp = str[i];
            snake[j] = '_';
            snake[++j] = temp;
        }
        else
            snake[j] = str[i];
        i++;
        j++;
    }
    snake[j] = '\0';
    to_lower(snake);
    return (snake);
}

int main(int argc, char **argv)
{
    char *output;

    if (argc == 2)
        output = to_snake(argv[1]);
    ft_strlen_putstr(output, 0);
    return (0);
}
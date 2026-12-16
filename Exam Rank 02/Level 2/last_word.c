#include <unistd.h>

// Write a program that takes a string and displays its last word followed by a \n.

int is_alpha(char c)
{
    return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'));
}

int ft_strlen(char *str)
{
    int i;

    i = 0;
    while (str[i])
        i++;
    return (i);
}

void ft_putstr(char *str, int start, int end)
{
    while (start <= end && str[start] != ' ')
    {
        write(1, &str[start], 1);
        start++;
    }
}

int main(int argc, char **argv)
{
    int i;
    int start;

    i = 0;
    if (argc == 2)
    {
        i = ft_strlen(argv[1]);
        while (i >= 0 && !is_alpha(argv[1][i]))
            i--;
        while (i >= 0 && argv[1][i] != ' ')
            i--;
        start = i + 1;
        i = ft_strlen(argv[1]);
        ft_putstr(argv[1], start, i);
    }
    write(1, "\n", 1);
    return (0);
}
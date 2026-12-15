int _CRT_glob = 0;

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

// Write a program that takes three strings:
// - The first and the third one are representations of base-10 signed integers that fit in an int.
// - The second one is an arithmetic operator chosen from: + - * / %

void ft_putchar(char c)
{
    write(1, &c, 1);
}

int main(int argc, char **argv)
{
    int i;
    int result;

    result = 0;
    i = 0;
    if (argc == 4)
    {
        if (argv[2][i] == '+')
            result = atoi(argv[1]) + atoi(argv[3]);
        else if (argv[2][i] == '-')
            result = atoi(argv[1]) - atoi(argv[3]);
        else if (argv[2][i] == '*')
            result = atoi(argv[1]) * atoi(argv[3]);
        else if (argv[2][i] == '/')
            result = atoi(argv[1]) / atoi(argv[3]);
        else if (argv[2][i] == '%')
            result = atoi(argv[1]) % atoi(argv[3]);
        printf("%d", result);
    }
    write(1, "\n", 1);
    return (0);
}
#include <unistd.h>

void ft_putchar(char c)
{
    write(1, &c, 1);
}

void ft_putstr(char *s)
{
    int i;

    i = 0;
    while (s[i])
        ft_putchar(s[i++]);
}

void ft_putnbr(int n)
{
    if (n < 10)
        ft_putchar(n + '0');
    if (n >= 10)
    {
        ft_putnbr(n / 10);
        ft_putnbr(n % 10);
    }
}

int ft_atoi(char *s)
{
    int i;
    int result;

    i = 0;
    result = 0;
    while (s[i] >= '0' && s[i] <= '9')
    {
        result = result * 10 + (s[i] - '0');
        i++;
    }
    return (result);
}

void print_tab(int n)
{
    int i;

    i = 1;
    while (i <= 9)
    {
        ft_putnbr(i);
        ft_putstr(" x ");
        ft_putnbr(n);
        ft_putstr(" = ");
        ft_putnbr(n * i);
        ft_putchar('\n');
        i++;
    }
}

int main(int argc, char **argv)
{
    int n;

    if (argc == 2)
        print_tab(ft_atoi(argv[1]));
    else
        write(1, "\n", 1);
    return (0);
}

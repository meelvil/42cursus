#include <unistd.h>

void ft_putchar(char c)
{
    write(1, &c, 1);
}

void ft_putnbr(int n)
{
    if (n >= 0 && n <= 9)
        ft_putchar(n + '0');
    if (n >= 10)
    {
        ft_putnbr(n / 10);
        ft_putnbr(n % 10);
    }
}

int main(int argc, char **argv)
{
    int i;

    i = 0;
    if (argc > 1)
    {
        while (argv[i])
            i++;
        ft_putnbr(i - 1);
    }
    write(1, "\n", 1);
    return (0);
}
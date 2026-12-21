#include <unistd.h>

void ft_putchar(char c)
{
    write(1, &c, 1);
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

int hidenp(char *s1, char *s2)
{
    int i;
    int j;

    i = 0;
    j = 0;
    while (s1[i] && s2[j])
    {
        if (s1[i] == s2[j])
            i++;
        j++;
    }
    return (s1[i] == '\0');
}

int main(int argc, char **argv)
{
    int i;

    if (argc == 3)
    {
        i = hidenp(argv[1], argv[2]);
        ft_putnbr(i);
    }
    write(1, "\n", 1);
    return (0);
}

#include <unistd.h>

void ft_putchar(char c)
{
    write(1, &c, 1);
}

int ft_atoi(char *s)
{
    int i;
    int result;

    i = 0;
    result = 0;
    while (s[i])
    {
        result = result * 10 + (s[i] - '0');
        i++;
    }
    return (result);
}

void print_hex(int n)
{
    char *hex = "0123456789abcdef";

    if (n > 15)
        print_hex(n / 16);
    ft_putchar(hex[n % 16]);
}

int main(int argc, char **argv)
{
    if (argc == 2)
        print_hex(ft_atoi(argv[1]));
    write(1, "\n", 1);
    return (0);
}

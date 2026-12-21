#include <stdio.h>

unsigned int lcm(unsigned int a, unsigned int b)
{
    unsigned int x;

    if (a == 0 || b == 0)
        return (0);
    if (a > b)
        x = a;
    else
        x = b;
    while (x % a != 0 || x % b != 0)
        x++;
    return (x);
}

// int main(void)
// {
//     unsigned int a = 9;
//     unsigned int b = 7;

//     printf("%u\n", lcm(a, b));
//     return (0);
// }

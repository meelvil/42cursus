#include <stdio.h>
#include <stdlib.h>

void find_num(int a, int b)
{
    int x;

    if (a > b)
        x = a;
    else
        x = b;
    while (a % x != 0 || b % x != 0)
        x--;
    printf("%d", x);
}

int main(int argc, char **argv)
{
    if (argc == 3)
        find_num(atoi(argv[1]), atoi(argv[2]));
    printf("\n");
}

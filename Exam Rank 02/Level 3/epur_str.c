#include <unistd.h>

void print_epur(char *s)
{
    int i;

    i = 0;
    while (s[i] && (s[i] == ' ' || (s[i] >= 9 && s[i] <= 13)))
        i++;
    while (s[i])
    {
        if (s[i] == ' ' && s[i + 1] == ' ')
        {
            while (s[i] == ' ')
                i++;
            write(1, " ", 1);
        }
        write(1, &s[i], 1);
        i++;
    }
}

int main(int argc, char **argv)
{
    if (argc == 2)
        print_epur(argv[1]);
    write(1, "\n", 1);
    return (0);
}
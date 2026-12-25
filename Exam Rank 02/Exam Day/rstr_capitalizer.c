#include <unistd.h>

int is_alpha(char c)
{
    return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'));
}

int is_lower(char c)
{
    return (c >= 'a' && c <= 'z');
}

void turn_upper(char *s)
{
    int i;

    i = 0;
    while (s[i])
    {
        if (is_lower(s[i]))
            s[i] -= 32;
        i++;
    }
}

void rcapitalizer(char *s)
{
    int i;

    i = 0;
    turn_upper(s);
    if (is_alpha(s[0]))
    {
        s[0] += 32;
        write(1, &s[0], 1);
        i++;
    }
    while (s[i])
    {
        if (s[i] == ' ' && is_alpha(s[i + 1]))
            s[i + 1] += 32;
        write(1, &s[i], 1);
        i++;
    }
    write(1, "\n", 1);
}

int main(int argc, char **argv)
{
    int i;

    i = 1;
    if (argc > 1)
    {
        while (argv[i])
        {
            rcapitalizer(argv[i]);
            i++;
        }

    }
    write(1, "\n", 1);
    return (0);
}
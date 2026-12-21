#include <unistd.h>
#include <stdio.h>

int is_space(char c)
{
    return (c == ' ' || c == '\t');
}

int cntwords(char *s)
{
    int i = 0;
    int count = 0;

    while (s[i])
    {
        if (!is_space(s[i]))
        {
            count++;
            while (s[i] && !is_space(s[i]))
                i++;
        }
        else
            i++;
    }
    return (count);
}

int main(int argc, char **argv)
{
    char *s;
    int end = 0;
    int i = 0;
    int words = 0;

    if (argc == 2)
    {
        s = argv[1];
        words = cntwords(s);
        while (s[i])
            i++;
        while(words > 0)
        {
            while (i > 0 && is_space(s[i - 1]))
                i--;
            end = i;
            while (i > 0 && !is_space(s[i - 1]))
                i--;
            write(1, &s[i], end - i);
            words--;
            if (words > 0)
                write(1, " ", 1);
        }
    }
    write(1, "\n", 1);
    return (0);
}
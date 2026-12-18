#include <unistd.h>

void expand_str(char *s)
{
    int i;

    i = 0;
    while (s[i] && (s[i] == ' ' || s[i] == '\t'))
        i++;
    while (s[i])
    {
        if (s[i] == ' ' || s[i] == '\t')
        {
            while (s[i] == ' ' || s[i] == '\t')    
                i++;
            if (!s[i])
                break ;
            write(1, "   ", 3);
        }
        write(1, &s[i], 1);
        i++;
    }
}

int main(int argc, char **argv)
{
    if (argc == 2)
        expand_str(argv[1]);
    write(1, "\n", 1);
    return (0);
}
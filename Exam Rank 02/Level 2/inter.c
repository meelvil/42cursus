#include <unistd.h>

int appeared(char *s, char c, int pos)
{
    int i;

    i = 0;
    while (i < pos)
    {
        if (c == s[i])
            return (1);
        i++;
    }
    return (0);
}

void inter(char *s1, char *s2)
{
    int i;
    int j;

    i = 0;
    while (s1[i])
    {
        j = 0;
        while (s2[j])
        {
            if (s1[i] == s2[j])
            {
                if (!appeared(s1, s1[i], i))
                {
                    write(1, &s1[i], 1);
                    break ;
                }
            }
            j++;
        }
        i++;
    }
}

int main(int argc, char **argv)
{
    if (argc == 3)
        inter(argv[1], argv[2]);
    write(1, "\n", 1);
	return (0);
}
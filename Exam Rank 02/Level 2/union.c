#include <unistd.h>

int appeared_other(char *s, char c)
{
    int i;

    i = 0;
    while (s[i])
    {
        if (c == s[i])
            return (1);
        i++;
    }
    return (0);
}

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

void m_union(char *s1, char *s2)
{
    int i;
    int j;

    i = 0;
    while (s1[i])
    {
        if (!appeared(s1, s1[i], i))
            write(1, &s1[i], 1);
        i++;
    }
    j = 0;
    while (s2[j])
    {
        if (!appeared_other(s1, s2[j]) && !appeared(s2, s2[j], j))
            write(1, &s2[j], 1);
        j++;
    }
}

int main(int argc, char **argv)
{
    if (argc == 3)
        m_union(argv[1], argv[2]);
    write(1, "\n", 1);
	return (0);
}

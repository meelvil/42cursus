#include <unistd.h>

int ft_strlen(char *s)
{
    int i;

    i = 0;
    while (s[i])
        i++;
    return (i);
}
void ft_putstr(char *s)
{
    int i;

    i = 0;
    while (s[i])
    {
        write(1, &s[i], 1);
        i++;
    }
}

void wdmatch(char *s1, char *s2)
{
    int i;
    int j;
    int spot;

    i = 0;
    spot = 0;
    while (s1[i])
    {
        j = 0;
        while (s2[j])
        {
            if (s1[i] == s2[j])
            {
                spot++;
                break ;
            }
            j++;
        }
        i++;
    }
    if (spot == ft_strlen(s1))
        ft_putstr(s1);
}

int main(int argc, char **argv)
{
    if (argc == 3)
        wdmatch(argv[1], argv[2]);
    write(1, "\n", 1);
    return (0);
}
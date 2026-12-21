#include <stdlib.h>
#include <stdio.h>

static int is_space(char c)
{
    return (c == ' ' || c == '\t' || c == '\n');
}

static int cntwords(char *s)
{
    int i;
    int count;

    i = 0;
    count = 0;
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

char *wordsep(char *s)
{
    int i;
    char *word;

    i = 0;
    while (s[i] && !is_space(s[i]))
        i++;
    word = malloc(sizeof(char) * (i + 1));
    if (!word)
        return (NULL);
    i = 0;
    while (s[i] && !is_space(s[i]))
    {
        word[i] = s[i];
        i++;
    }
    word[i] = '\0';
    return (word);
}

char **ft_split(char *str)
{
    int i;
    int j;
    char **splitted;

    i = 0;
    j = 0;
    splitted = malloc(sizeof(char *) * (cntwords(str) + 1));
    if (!splitted)
        return (NULL);
    while (str[i])
    {
        if (!is_space(str[i]))
        {
            splitted[j] = wordsep(&str[i]);
            while (str[i] && !is_space(str[i]))
                i++;
            j++;
        }
        else
            i++;
    }
    splitted[j] = '\0';
    return (splitted);
}

// int main(int argc, char **argv)
// {
//     int i;
//     char **tab;

//     if (argc == 2)
//     {
//         tab = ft_split(argv[1]);
//         if (!tab)
//             return (1);
//         i = 0;
//         while (tab[i])
//         {
//             printf("%s\n", tab[i]);
//             free(tab[i]);
//             i++;
//         }
//         free(tab);
//     }
//     return (0);
// }

#include <stdio.h>

// Write a function that reverses (in-place) a string.

int ft_strlen(char *str)
{
    int i;

    i = 0;
    while (str[i])
        i++;
    return (i);    
}

char    *ft_strrev(char *str)
{
    int i;
    int j;
    char temp;
    
    i = ft_strlen(str) - 1;
    j = 0;
    while (i > j)
    {
        temp = str[j];
        str[j] = str[i];
        str[i] = temp;
        i--;
        j++;
    }
    return (str);
}

// int main(void)
// {
//     char output[] = "Melvil";
//     printf("%s\n", ft_strrev(output));
// }
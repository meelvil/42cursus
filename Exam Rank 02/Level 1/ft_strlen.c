#include <stdio.h>

// Function that returns the length of a string.

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

// int main(void)
// {
//     int i = ft_strlen("Poshy");
//     printf("%d\n", i);
// }

#include <unistd.h>

// Function that writes a string to the standard output.

void	ft_putstr(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		write(1, &str[i], 1);
		i++;
	}
}

// int main(void)
// {
//     ft_putstr("Poshy");
// }

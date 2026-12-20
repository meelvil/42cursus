#include <unistd.h>

// Program that displays the first word of a string, followed by a newline.

void ft_putstr(char *str, int start, int end)
{
	while (start < end)
	{
		write(1, &str[start], 1);
		start++;
	}
}

int	main(int argc, char *argv[])
{
	int	i;
	int start;

	i = 0;
	start = 0;
	if (argc == 2)
	{
		while (argv[1][i] == ' ' || argv[1][i] == '\t')
			i++;
		start = i;
		while (argv[1][i] && argv[1][i] != ' ')
			i++;
		ft_putstr(argv[1], start, i);
	}
	write(1, "\n", 1);
	return (0);
}

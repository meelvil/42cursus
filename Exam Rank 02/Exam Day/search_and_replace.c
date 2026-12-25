#include <unistd.h>

// Program that takes a string and two characters, and replaces every
// occurrence of the first character by the second one.

int	main(int argc, char *argv[])
{
	int	i;

	if (argc == 4)
	{
		while (argv[1][i])
		{
			if (argv[1][i] == argv[2][i])
			{
				argv[1][i] = argv[3][i];
				write(1, &argv[1][i], 1);
			}
			else
				write(1, &argv[1][i], 1);
			i++;
		}
	}
	write(1, "\n", 1);
	return (0);
}

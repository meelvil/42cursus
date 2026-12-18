#include <stdio.h>
#include <stdlib.h>

// Write a function tha determines if n is power of 2.

int	is_power_of_2(unsigned int n)
{
	if (n % 2 == 0)
		return (1);
	return (0);
}

// int	main(int argc, char **argv)
// {
// 	if (argc == 2)
// 		printf("%d\n", is_power_of_2(atoi(argv[1])));
// 	return (0);
// }

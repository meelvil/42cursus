#include <stdio.h>

// Function that swaps the contents of two integers given by address.

void	ft_swap(int *a, int *b)
{
	int	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

// int	main(void)
// {
// 	int	a = 14;
// 	int	b = 3;

// 	ft_swap(&a, &b);
// 	printf("%d\n", b);
// }

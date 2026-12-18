#include <unistd.h>

// Program that prints numbers 1 to 100, replacing multiples of 3 with fizz,
// of 5 with buzz and of both with fizzbuzz.

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

void	ft_putnbr(int n)
{
	if (n >= 0 && n <= 9)
		ft_putchar(n + '0');
	if (n >= 10)
	{
		ft_putnbr(n / 10);
		ft_putnbr(n % 10);
	}
}

int	main(void)
{
	int	i;

	i = 1;
	while (i <= 100)
	{
		if (i % 3 == 0)
		{
			if (i % 5 == 0)
				write(1, "fizzbuzz", 8);
			else
				write(1, "fizz", 4);
		}
		else if (i % 5 == 0)
			write(1, "buzz", 4);
		else
			ft_putnbr(i);
		write(1, "\n", 1);
		i++;
	}
}

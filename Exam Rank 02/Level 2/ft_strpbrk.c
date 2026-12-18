#include <stddef.h>
#include <stdio.h>

char	*ft_strpbrk(const char *s, const char *accept)
{
	int	i;
	int	j;

	i = 0;
	while (s[i])
	{
		j = 0;
		while (accept[j])
		{
			if (s[i] == accept[j])
				return ((char *) &s[i]);
			j++;
		}
		i++;
	}
	return (NULL);
}

// int	main(int argc, char **argv)
// {
//     char *output;
    
//     output = NULL;
// 	if (argc == 3)
//     {
// 		output = ft_strpbrk(argv[1], argv[2]);
//         if (!output)
//             return (0);
// 		printf("%s\n", output);
//     }
// 	return (0);
// }

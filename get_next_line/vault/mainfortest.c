/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   mainfortest.c                                     :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: mbou-ani <mbou-ani@student.42.fr>         #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/30 00:27:55 by mbou-ani         #+#    #+#              */
/*   Updated: 2026/12/01 13:43:17 by mbou-ani        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(int argc, char *argv[])
{
	char	*output;
	int		fd;
	int		i;

	if (argc < 2)
		return (0);
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		return (1);
	i = 1;
	while (1)
	{
		output = get_next_line(fd);
		if (!output)
			break ;
		printf("appel %d : %s\n", i, output);
		free(output);
		i++;
	}
	close(fd);
	return (0);
}

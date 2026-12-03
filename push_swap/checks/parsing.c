/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edolemai <edolemai@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:25:24 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/03 08:09:43 by edolemai         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "includes/push_swap.h"

static int	atoi_check(char *str, int *out)
{
	int			i;
	int			sign;
	long int	result;

	i = 0;
	sign = 1;
	result = 0;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i++] == '-')
			sign = sign * -1;
	}
	if (!str[i])
		return (0);
	while (str[i])
	{
		if ((str[i] < '0' || str[i] > '9'))
			return (errors(), 0);
		result = result * 10 + (str[i] - '0');
		if (result * sign > 2147483647 || result * sign < -2147483648)
			return (0);
		i++;
	}
	*out = (int)(result * sign);
	return (1);
}

static int	double_check(t_stacks *s)
{
	int	i;
	int	j;

	i = 0;
	while (s->a[i])
	{
		j = i + 1;
		while (s->a[j])
		{
			if (s->a[i] == s->a[j])
				return (errors(), 0);
			j++;
		}
		i++;
	}
	return (1);
}

int	*parse_stacks(t_stacks *s, int argc, char *argv[])
{
	int	index;

	s->a = malloc(sizeof(int) * (argc - 1));
	if (!s->a)
		return (NULL);
	s->b = malloc(sizeof(int) * (argc - 1));
	if (!s->b)
	{
		free(s->a);
		return (NULL);
	}
	s->size_a = argc - 1;
	s->size_b = 0;
	index = 1;
	while (index < argc)
	{
		if (!atoi_check(argv[index], &s->a[index - 1]) || !double_check(s))
			return (NULL);
		index++;
	}
	return (s->a);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stacks.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edolemai <edolemai@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:25:24 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/13 13:03:16 by edolemai         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"
#include <stdlib.h>

static int	atoi_check(char *str, int *out)
{
	int			i;
	int			sign;
	long long	result;

	i = 0;
	sign = 1;
	result = 0;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i++] == '-')
			sign = sign * -1;
	}
	if (!str[i] || str[i] == ' ')
		return (errors(), 0);
	while (str[i] && str[i] != ' ')
	{
		if ((str[i] < '0' || str[i] > '9'))
			return (errors(), 0);
		result = result * 10 + (str[i] - '0');
		if (result * sign > 2147483647 || result * sign < -2147483648)
			return (errors(), 0);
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
	while (i < s->size_a - 1)
	{
		j = i + 1;
		while (j < s->size_a)
		{
			if (s->a[i] == s->a[j])
				return (errors(), 0);
			j++;
		}
		i++;
	}
	return (1);
}

static int	parse_arg(t_stacks *s, char *arg)
{
	int	i;
	int	found;

	i = 0;
	found = 0;
	while (arg[i])
	{
		while (arg[i] == ' ')
			i++;
		if (!arg[i])
			break ;
		if (s->size_a >= 4096)
			return (errors(), 0);
		if (!atoi_check(arg + i, &s->a[s->size_a]))
			return (0);
		s->size_a++;
		found = 1;
		while (arg[i] && arg[i] != ' ')
			i++;
	}
	if (!found)
		return (errors(), 0);
	return (1);
}

int	*parse_stacks(t_stacks *s, int argc, char *argv[])
{
	int	index;
	int	i;

	i = 0;
	while (i < OP_TOTAL)
		s->ops[i++] = 0;
	s->size_a = 0;
	s->size_b = 0;
	index = 1;
	while (index < argc)
	{
		if (!is_flag(argv[index]) && !parse_arg(s, argv[index]))
			return (NULL);
		index++;
	}
	if (!double_check(s))
		return (0);
	return (s->a);
}

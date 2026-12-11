/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   utils.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: mbou-ani <mbou-ani@student.42.fr>         #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/04 16:55:38 by mbou-ani         #+#    #+#              */
/*   Updated: 2026/12/11 14:50:05 by mbou-ani        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"
#include "../includes/push_swap.h"

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i])
	{
		if (s1[i] != s2[i])
			return (s1[i] - s2[i]);
		i++;
	}
	return (s1[i] - s2[i]);
}

void	shift_left(int *stack, int size)
{
	int	i;

	i = 0;
	while (i < size - 1)
	{
		stack[i] = stack[i + 1];
		i++;
	}
}

void	shift_right(int *stack, int size)
{
	int	i;

	i = size - 1;
	while (i > 0)
	{
		stack[i] = stack[i - 1];
		i--;
	}
}

void	put_op(t_stacks *s, t_op operation, char *name)
{
	s->ops[operation]++;
	if (!s->quiet)
		ft_printf("%s\n", name);
}

int	calc_op(t_stacks *s)
{
	int	i;
	int	total;

	i = 0;
	total = 0;
	while (i < OP_TOTAL)
	{
		total += s->ops[i];
		i++;
	}
	return (total);
}

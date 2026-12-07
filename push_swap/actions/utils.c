/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:55:38 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/07 14:35:55 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"
#include "../includes/push_swap.h"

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

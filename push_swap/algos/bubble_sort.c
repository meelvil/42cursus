/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   bubble_sort.c                                     :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: mbou-ani <mbou-ani@student.42.fr>         #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/07 13:04:04 by mbou-ani         #+#    #+#              */
/*   Updated: 2026/12/07 18:56:13 by mbou-ani        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int	findmin(t_stacks *s)
{
	int	min;
	int	i;

	i = 1;
	min = 0;
	while (i < s->size_a)
	{
		if (s->a[i] < s->a[min])
			min = i;
		i++;
	}
	return (min);
}

void	put_on_top(t_stacks *s, int index)
{
	int	count;

	if (index <= s->size_a / 2)
	{
		while (index-- > 0)
			ra(s);
	}
	else
	{
		count = s->size_a - index;
		{
			while (count-- > 0)
				rra(s);
		}
	}
}

void	bubble_sort(t_stacks *s)
{
	int	i;

	i = 0;
	while (compute_disorder(s) > 0.0)
	{
		put_on_top(s, findmin(s));
		if (compute_disorder(s) > 0.0)
			pb(s);
		i++;
	}
	while (s->size_b > 0)
		pa(s);
}

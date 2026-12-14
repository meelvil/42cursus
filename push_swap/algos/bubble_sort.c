/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bubble_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edolemai <edolemai@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:04:04 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/13 13:07:07 by edolemai         ###   ########lyon.fr   */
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

void	put_on_top(t_stacks *s, int index, int bench)
{
	int	count;

	if (index <= s->size_a / 2)
	{
		while (index-- > 0)
			ra(s, bench);
	}
	else
	{
		count = s->size_a - index;
		{
			while (count-- > 0)
				rra(s, bench);
		}
	}
}

static int	is_sorted(t_stacks *s)
{
	int	i;

	i = 0;
	while (i < s->size_a - 1)
	{
		if (s->a[i] > s->a[i + 1])
			return (0);
		i++;
	}
	return (1);
}

void	bubble_sort(t_stacks *s, int bench)
{
	while (!is_sorted(s))
	{
		put_on_top(s, findmin(s), bench);
		if (!is_sorted(s))
			pb(s, bench);
	}
	while (s->size_b > 0)
		pa(s, bench);
}

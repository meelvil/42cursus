/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_three_five.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 09:54:13 by edolemai          #+#    #+#             */
/*   Updated: 2026/12/14 11:43:08 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	sort_three(t_stacks *s, int bench)
{
	bench = 1;
	if (s->a[0] > s->a[1] && s->a[1] > s->a[2])
	{
		sa(s, bench);
		rra(s, bench);
	}
	else if (s->a[0] > s->a[1] && s->a[1] < s->a[2] && s->a[0] > s->a[2])
		ra(s, bench);
	else if (s->a[0] < s->a[1] && s->a[1] > s->a[2] && s->a[0] < s->a[2])
	{
		sa(s, bench);
		ra(s, bench);
	}
	else if (s->a[0] > s->a[1])
		sa(s, bench);
	else if (s->a[1] > s->a[2])
		rra(s, bench);
}

static int	find_min_pos(t_stacks *s)
{
	int	i;
	int	min;

	i = 0;
	min = 0;
	while (i < s->size_a)
	{
		if (s->a[i] < s->a[min])
			min = i;
		i++;
	}
	return (min);
}

static void	push_min(t_stacks *s, int bench)
{
	int	pos;

	pos = find_min_pos(s);
	if (pos <= s->size_a / 2)
		while (pos-- > 0)
			ra(s, bench);
	else
		while (pos++ < s->size_a)
			rra(s, bench);
	pb(s, bench);
}

void	sort_five(t_stacks *s, int bench)
{
	bench = 1;
	while (s->size_a > 3)
		push_min(s, bench);
	sort_three(s, bench);
	while (s->size_b > 0)
		pa(s, bench);
}

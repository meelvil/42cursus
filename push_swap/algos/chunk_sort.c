/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:43:25 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/11 12:54:55 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static void	put_on_top(t_stacks *s, int index, int bench)
{
	int	count;

	if (index <= s->size_b / 2)
	{
		while (index-- > 0)
			rb(s, bench);
	}
	else
	{
		count = s->size_b - index;
		{
			while (count-- > 0)
				rrb(s, bench);
		}
	}
}

static void	decreasing_sort(t_stacks *s, int chunk_size, int bench)
{
	int	start;
	int	end;
	int	remaining;

	start = 0;
	end = chunk_size - 1;
	while (s->size_a > 0)
	{
		remaining = s->size_a;
		while (remaining > 0 && s->size_a > 0)
		{
			if (s->a[0] >= start && s->a[0] <= end)
				pb(s, bench);
			else
				ra(s, bench);
			remaining--;
		}
		start += chunk_size;
		end += chunk_size;
	}
}

static int	find_index(t_stacks *s, int target)
{
	int	index;

	index = 0;
	while (index < s->size_b)
	{
		if (s->b[index] == target)
			return (index);
		index++;
	}
	return (-1);
}

static void	creasing_sort(t_stacks *s, int bench)
{
	int	target;

	target = s->size_b - 1;
	while (s->size_b > 0)
	{
		put_on_top(s, find_index(s, target), bench);
		target--;
		pa(s, bench);
	}
}

void	chunk_sort(t_stacks *s, int bench)
{
	int	chunk_count;
	int	chunk_size;

	chunk_count = 0;
	while (chunk_count * chunk_count < s->size_a)
		chunk_count++;
	chunk_size = (s->size_a + chunk_count - 1) / chunk_count;
	index_ranking(s);
	decreasing_sort(s, chunk_size, bench);
	creasing_sort(s, bench);
}

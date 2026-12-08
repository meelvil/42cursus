/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:43:40 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/08 13:43:18 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static void	sort_by_digits(t_stacks *s, int div)
{
	int	digit;
	int	remaining;

	digit = 0;
	while (digit < 10)
	{
		remaining = s->size_a;
		while (remaining > 0)
		{
			if ((s->a[0] / div) % 10 == digit)
				pb(s);
			else
				ra(s);
			remaining--;
		}
		digit++;
	}
	while (s->size_b > 0)
		pa(s);
}

void	radix_sort(t_stacks *s)
{
	int	max;
	int	div;

	index_ranking(s);
	div = 1;
	max = s->size_a - 1;
	while (max / div > 0)
	{
		sort_by_digits(s, div);
		div *= 10;
	}
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:43:40 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/11 13:54:27 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static void	sort_by_bit(t_stacks *s, int bit, int bench)
{
	int	remaining;

	remaining = s->size_a;
	while (remaining > 0)
	{
		if (((s->a[0] >> bit) & 1) == 1)
			ra(s, bench);
		else
			pb(s, bench);
		remaining--;
	}
	while (s->size_b > 0)
		pa(s, bench);
}

void	radix_sort(t_stacks *s, int bench)
{
	int	max;
	int	bit;

	index_ranking(s);
	bit = 0;
	max = s->size_a - 1;
	while ((max >> bit) != 0)
	{
		sort_by_bit(s, bit, bench);
		bit++;
	}
}

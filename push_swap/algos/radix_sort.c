/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:43:40 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/10 15:38:30 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static void	sort_by_bit(t_stacks *s, int bit)
{
	int	remaining;

	remaining = s->size_a;
	while (remaining > 0)
	{
		if (((s->a[0] >> bit) & 1) == 0)
			pb(s, 1);
		else
			ra(s, 1);
		remaining--;
	}
	while (s->size_b > 0)
		pa(s, 1);
}

void	radix_sort(t_stacks *s)
{
	int	max;
	int	bit;

	index_ranking(s);
	bit = 0;
	max = s->size_a - 1;
	while ((max >> bit) > 0)
	{
		sort_by_bit(s, bit);
		bit++;
	}
}

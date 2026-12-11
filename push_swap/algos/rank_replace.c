/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank_replace.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 13:42:12 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/10 15:20:04 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	index_ranking(t_stacks *s)
{
	int	i;
	int	j;
	int	rank;

	i = 0;
	while (i < s->size_a)
	{
		rank = 0;
		j = 0;
		while (j < s->size_a)
		{
			if (s->a[j] < s->a[i])
				rank++;
			j++;
		}
		s->b[i] = rank;
		i++;
	}
	i = 0;
	while (i < s->size_a)
	{
		s->a[i] = s->b[i];
		i++;
	}
}

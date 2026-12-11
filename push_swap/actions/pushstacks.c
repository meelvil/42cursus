/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pushstacks.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 23:49:38 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/10 15:16:14 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	pa(t_stacks *s, int print)
{
	if (s->size_b == 0)
		return ;
	shift_right(s->a, s->size_a + 1);
	s->a[0] = s->b[0];
	shift_left(s->b, s->size_b);
	s->size_a++;
	s->size_b--;
	if (print)
		put_op(s, OP_PA, "pa");
}

void	pb(t_stacks *s, int print)
{
	if (s->size_a == 0)
		return ;
	shift_right(s->b, s->size_b + 1);
	s->b[0] = s->a[0];
	shift_left(s->a, s->size_a);
	s->size_a--;
	s->size_b++;
	if (print)
		put_op(s, OP_PB, "pb");
}

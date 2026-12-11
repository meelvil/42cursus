/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   revrotastacks.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 23:48:21 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/10 15:17:17 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	rra(t_stacks *s, int print)
{
	int	temp;

	if (s->size_a <= 1)
		return ;
	temp = s->a[s->size_a - 1];
	shift_right(s->a, s->size_a);
	s->a[0] = temp;
	if (print)
		put_op(s, OP_RRA, "rra");
}

void	rrb(t_stacks *s, int print)
{
	int	temp;

	if (s->size_b <= 1)
		return ;
	temp = s->b[s->size_b - 1];
	shift_right(s->b, s->size_b);
	s->b[0] = temp;
	if (print)
		put_op(s, OP_RRB, "rrb");
}

void	rrr(t_stacks *s, int print)
{
	int	tempa;
	int	tempb;

	if (s->size_a > 1)
	{
		tempa = s->a[s->size_a - 1];
		shift_right(s->a, s->size_a);
		s->a[0] = tempa;
	}
	if (s->size_b > 1)
	{
		tempb = s->b[s->size_b - 1];
		shift_right(s->b, s->size_b);
		s->b[0] = tempb;
	}
	if (print)
		put_op(s, OP_RRR, "rrr");
}

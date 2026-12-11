/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotastacks.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 23:49:00 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/10 15:17:56 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	ra(t_stacks *s, int print)
{
	int	temp;

	if (s->size_a <= 1)
		return ;
	temp = s->a[0];
	shift_left(s->a, s->size_a);
	s->a[s->size_a - 1] = temp;
	if (print)
		put_op(s, OP_RA, "ra");
}

void	rb(t_stacks *s, int print)
{
	int	temp;

	if (s->size_b <= 1)
		return ;
	temp = s->b[0];
	shift_left(s->b, s->size_b);
	s->b[s->size_b - 1] = temp;
	if (print)
		put_op(s, OP_RB, "rb");
}

void	rr(t_stacks *s, int print)
{
	int	tempa;
	int	tempb;

	if (s->size_a > 1)
	{
		tempa = s->a[0];
		shift_left(s->a, s->size_a);
		s->a[s->size_a - 1] = tempa;
	}
	if (s->size_b > 1)
	{
		tempb = s->b[0];
		shift_left(s->b, s->size_b);
		s->b[s->size_b - 1] = tempb;
	}
	if (print)
		put_op(s, OP_RR, "rr");
}

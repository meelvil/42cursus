/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swapstacks.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 23:45:13 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/10 15:18:04 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	sa(t_stacks *s, int print)
{
	int	temp;

	if (s->size_a <= 1)
		return ;
	temp = s->a[0];
	s->a[0] = s->a[1];
	s->a[1] = temp;
	if (print)
		put_op(s, OP_SA, "sa");
}

void	sb(t_stacks *s, int print)
{
	int	temp;

	if (s->size_b <= 1)
		return ;
	temp = s->b[0];
	s->b[0] = s->b[1];
	s->b[1] = temp;
	if (print)
		put_op(s, OP_SB, "sb");
}

void	ss(t_stacks *s, int print)
{
	int	tempa;
	int	tempb;

	if (s->size_a > 1)
	{
		tempa = s->a[0];
		s->a[0] = s->a[1];
		s->a[1] = tempa;
	}
	if (s->size_b > 1)
	{
		tempb = s->b[0];
		s->b[0] = s->b[1];
		s->b[1] = tempb;
	}
	if (print)
		put_op(s, OP_SS, "ss");
}

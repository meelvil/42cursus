/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swapstacks.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 23:45:13 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/02 14:58:48 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <unistd.h>

// swaps a[0] and a[1] if size_a >= 2, then writes "sa\n"

void	sa(t_stacks *s)
{
	int	temp;

	temp = s->a[0];
	s->a[0] = s->a[1];
	s->a[1] = temp;
	write(1, "sa\n", 3);
}

// swaps b[0] and b[1] if size_b >= 2, then writes "sb\n"

void	sb(t_stacks *s)
{
	int	temp;

	temp = s->b[0];
	s->b[0] = s->b[1];
	s->b[1] = temp;
	write(1, "sb\n", 3);
}

void	ss(t_stacks *s)
{
	int	tempa;
	int	tempb;

	tempa = s->a[0];
	s->a[0] = s->a[1];
	s->a[1] = tempa;
	tempb = s->b[0];
	s->b[0] = s->b[1];
	s->b[1] = tempb;
	write(1, "ss\n", 3);
}

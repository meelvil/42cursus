/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swapstacks.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 23:45:13 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/02 12:24:09 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <unistd.h>

// swaps a[0] and a[1] if size_a >= 2, then writes "sa\n"

void	sa(t_stacks *s)
{
	(void) s;
	write(1, "sa/n", 3);
}

// swaps b[0] and b[1] if size_b >= 2, then writes "sb\n"

void	sb(t_stacks *s)
{
	(void) s;
	write(1, "sb/n", 3);
}

void	ss(t_stacks *s)
{
	(void) s;
	write(1, "ss/n", 3);
}

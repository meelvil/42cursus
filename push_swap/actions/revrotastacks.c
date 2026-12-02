/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   revrotastacks.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 23:48:21 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/02 14:53:31 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <unistd.h>

void	rra(t_stacks *s)
{
	(void) s;
	write(1, "rra\n", 3);
}

void	rrb(t_stacks *s)
{
	(void) s;
	write(1, "rrb\n", 3);
}

void	rrr(t_stacks *s)
{
	(void) s;
	write(1, "rrr\n", 3);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotastacks.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edolemai <edolemai@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 23:49:00 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/03 08:08:53 by edolemai         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"
#include <unistd.h>

void	ra(t_stacks *s)
{
	(void) s;
	write(1, "ra\n", 3);
}

void	rb(t_stacks *s)
{
	(void) s;
	write(1, "rb\n", 3);
}

void	rr(t_stacks *s)
{
	(void) s;
	write(1, "rr\n", 3);
}

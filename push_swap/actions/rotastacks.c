/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotastacks.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 23:49:00 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/02 14:53:19 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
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

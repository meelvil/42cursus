/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pushstacks.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edolemai <edolemai@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 23:49:38 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/03 08:08:26 by edolemai         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"
#include <unistd.h>

void	pa(t_stacks *s)
{
	(void) s;
	write(1, "pa\n", 3);
}

void	pb(t_stacks *s)
{
	(void) s;
	write(1, "pb\n", 3);
}

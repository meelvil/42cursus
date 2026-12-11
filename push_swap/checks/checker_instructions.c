/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_instructions.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:42:04 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/11 11:32:50 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

int	execute_instruction(t_stacks *s, char *instruction)
{
	if (!ft_strcmp(instruction, "sa\n"))
		sa(s, 0);
	else if (!ft_strcmp(instruction, "sb\n"))
		sb(s, 0);
	else if (!ft_strcmp(instruction, "ss\n"))
		ss(s, 0);
	else if (!ft_strcmp(instruction, "pa\n"))
		pa(s, 0);
	else if (!ft_strcmp(instruction, "pb\n"))
		pb(s, 0);
	else if (!ft_strcmp(instruction, "ra\n"))
		ra(s, 0);
	else if (!ft_strcmp(instruction, "rb\n"))
		rb(s, 0);
	else if (!ft_strcmp(instruction, "rr\n"))
		rr(s, 0);
	else if (!ft_strcmp(instruction, "rra\n"))
		rra(s, 0);
	else if (!ft_strcmp(instruction, "rrb\n"))
		rrb(s, 0);
	else if (!ft_strcmp(instruction, "rrr\n"))
		rrr(s, 0);
	else
		return (0);
	return (1);
}

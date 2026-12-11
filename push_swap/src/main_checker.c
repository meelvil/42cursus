/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_checker.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edolemai <edolemai@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:51:58 by edolemai          #+#    #+#             */
/*   Updated: 2026/12/10 14:43:46 by edolemai         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"
#include "../includes/get_next_line.h"
#include "../includes/push_swap.h"

int	main(int argc, char **argv)
{
	t_stacks s;
	char *instructions;

	if (!parse_stacks(&s, argc, argv) || s.size_a == 0)
		return (0);
	instructions = get_next_line(0);
	while (instructions)
	{
		if (!execute_instruction(&s, instructions))
		{
			free(instructions);
			errors();
			return (1);
		}
		free(instructions);
		instructions = get_next_line(0);
	}
	if (compute_disorder(&s) == 0.0 && s.size_b == 0)
		ft_printf("OK\n");
	else
		ft_printf("KO\n");
	return (0);
}
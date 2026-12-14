/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_checker_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:51:58 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/14 11:40:16 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"
#include "../includes/get_next_line_bonus.h"
#include "../includes/push_swap.h"

static int	has_flag(int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (is_flag(argv[i]))
			return (1);
		i++;
	}
	return (0);
}

static int	run_instructions(t_stacks *s)
{
	char	*instruction;

	instruction = get_next_line(0);
	while (instruction)
	{
		if (!execute_instruction(s, instruction))
		{
			free(instruction);
			get_next_line(-1);
			return (0);
		}
		free(instruction);
		instruction = get_next_line(0);
	}
	return (1);
}

int	main(int argc, char **argv)
{
	t_stacks	s;

	if (argc < 2)
		return (0);
	if (has_flag(argc, argv))
		return (errors(), 1);
	if (!parse_stacks(&s, argc, argv))
		return (1);
	if (!run_instructions(&s))
		return (errors(), 1);
	if (compute_disorder(&s) == 0.0 && s.size_b == 0)
		ft_printf("OK\n");
	else
		ft_printf("KO\n");
	return (0);
}

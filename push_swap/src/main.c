/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   main.c                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: mbou-ani <mbou-ani@student.42.fr>         #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/19 12:17:12 by mbou-ani         #+#    #+#              */
/*   Updated: 2026/12/11 14:46:03 by mbou-ani        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"

int	main(int argc, char *argv[])
{
	t_stacks	s;
	char		*model;
	char		*complexity;
	float		disorder;
	int			bench;

	model = ADAPTIVE;
	bench = 0;
	if (argc < 2 || !parse_flags(argc, argv, &model, &bench))
		return (0);
	if (!parse_stacks(&s, argc, argv) || s.size_a == 0)
		return (0);
	s.quiet = bench;
	disorder = compute_disorder(&s);
	if (disorder > 0.0)
	{
		complexity = dispatcher(&s, is_known_model(model, disorder));
		if (bench)
			print_bench(&s, model, complexity, disorder);
	}
	return (0);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:17:12 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/14 11:48:06 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"

static char	*run_sort(t_stacks *s, char *model, float disorder)
{
	char	*known;

	known = is_known_model(model, disorder);
	if (!ft_strcmp(model, ADAPTIVE) && s->size_a > 100
		&& disorder >= 0.05 && disorder < 0.2)
		known = COMPLEX;
	if (s->size_a > 5)
		return (dispatcher(s, known, disorder));
	if (disorder > 0.0 && s->size_a == 2)
		sa(s, 1);
	else if (disorder > 0.0 && s->size_a == 3)
		sort_three(s, 1);
	else if (disorder > 0.0)
		sort_five(s, 1);
	return (dispatcher(s, known, 0.0));
}

int	main(int argc, char *argv[])
{
	t_stacks	s;
	char		*model;
	char		*complexity;
	float		disorder;
	int			bench;

	model = ADAPTIVE;
	bench = 0;
	complexity = NULL;
	if (argc < 2 || !parse_flags(argc, argv, &model, &bench))
		return (0);
	if (!parse_stacks(&s, argc, argv) || s.size_a == 0)
		return (0);
	disorder = compute_disorder(&s);
	complexity = run_sort(&s, model, disorder);
	if (bench)
		print_bench(&s, model, complexity, disorder);
	return (0);
}

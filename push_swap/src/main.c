/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edolemai <edolemai@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:17:12 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/10 11:05:44 by edolemai         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"

int	main(int argc, char *argv[])
{
	t_stacks	s;
	char		*model;
	float		disorder;

	model = ADAPTIVE;
	if (argc < 2 || !parse_flags(argc, argv, &model))
		return (0);
	if (!parse_stacks(&s, argc, argv) || s.size_a == 0)
		return (0);
	disorder = compute_disorder(&s);
	if (disorder > 0.0)
	{
		model = is_known_model(model, disorder);
		dispatcher(&s, model);
	}
	return (0);
}

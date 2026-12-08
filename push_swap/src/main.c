/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:17:12 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/08 13:52:12 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/ft_printf.h"
#include "includes/push_swap.h"
#include <stdio.h>

int	main(int argc, char *argv[])
{
	t_stacks	s;
	int			i;
	char		*model;
	float		disorder;
	int			nline;

	model = ADAPTIVE;
	if (argc < 2 || !parse_flags(argc, argv, &model))
		return (0);
	if (!parse_stacks(&s, argc, argv) || s.size_a == 0)
		return (0);
	// Can be removed, just for debug output
	i = 0;
	nline = 0;
	while (i < s.size_a)
	{
		if (nline == 10)
			ft_printf("\n");
		ft_printf("[%d] ", s.a[i]);
		i++;
		nline++;
	}
	ft_printf("\n");
	// End
	disorder = compute_disorder(&s);
	if (disorder > 0.0)
	{
		printf("Disorder : %f\n", disorder);
		model = is_known_model(model, disorder);
		ft_printf("Model chosen : %s\n", model);
		dispatcher(&s, model);
		ft_printf("Operation : %d\n", calc_op(&s));
	}
	// Can be removed, just for debug output
	i = 0;
	nline = 0;
	while (i < s.size_a)
	{
		if (nline == 10)
			ft_printf("\n");
		ft_printf("[%d] ", s.a[i]);
		i++;
		nline++;
	}
	ft_printf("\n");
	// End
	return (0);
}

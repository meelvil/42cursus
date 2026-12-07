/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:17:12 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/07 15:59:43 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/ft_printf.h"
#include "includes/push_swap.h"
#include <stdio.h>
#include <unistd.h>

int	main(int argc, char *argv[])
{
	t_stacks	s;
	int			i;
	char		*model;
	float		disorder;

	model = ADAPTIVE;
	if (argc < 2 || !parse_flags(argc, argv, &model))
		return (0);
	if (!parse_stacks(&s, argc, argv) || s.size_a == 0)
		return (0);
	i = 0;
	disorder = compute_disorder(&s);
	if (disorder > 0.0)
	{
		printf("Disorder : %f\n", disorder);
		model = is_known_model(model, disorder);
		ft_printf("Model chosen : %s\n", model);
		i = 0;
		bubble_sort(&s);
		ft_printf("Operation : %d\n", calc_op(&s));
	}
	while (i < s.size_a)
	{
		ft_printf("%d\n", s.a[i]);
		i++;
	}
	return (0);
}

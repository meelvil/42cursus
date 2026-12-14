/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatcher.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:42:06 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/11 15:04:24 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static	void	assign_values(char *models[3], char *algos[3],
	void (*sorts[3])(t_stacks *, int))
{
	sorts[0] = bubble_sort;
	sorts[1] = chunk_sort;
	sorts[2] = radix_sort;
	models[0] = "--simple";
	models[1] = "--medium";
	models[2] = "--complex";
	algos[0] = "O(n\xC2\xB2)";
	algos[1] = "O(n\xe2\x88\x9an)";
	algos[2] = "O(n log n)";
}

char	*dispatcher(t_stacks *s, char *model, float disorder)
{
	int		i;
	char	*models[3];
	char	*algos[3];
	void	(*sorts[3])(t_stacks *, int);

	assign_values(models, algos, sorts);
	i = 0;
	while (i < 3)
	{
		if (ft_strcmp(model, models[i]) == 0)
		{
			if (disorder > 0.0)
				sorts[i](s, 1);
			return (algos[i]);
		}
		i++;
	}
	return (NULL);
}

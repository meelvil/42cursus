/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   dispatcher.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: mbou-ani <mbou-ani@student.42.fr>         #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/07 13:42:06 by mbou-ani         #+#    #+#              */
/*   Updated: 2026/12/07 19:30:43 by mbou-ani        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	dispatcher(t_stacks *s, char *model)
{
	if (ft_strcmp(model, "--simple") == 0)
		bubble_sort(s);
	else if (ft_strcmp(model, "--medium") == 0)
		bubble_sort(s);
	else if (ft_strcmp(model, "--complex") == 0)
		bubble_sort(s);
}

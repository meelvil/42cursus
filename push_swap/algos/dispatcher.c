/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatcher.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edolemai <edolemai@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:42:06 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/09 07:59:47 by edolemai         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	dispatcher(t_stacks *s, char *model)
{
	if (ft_strcmp(model, "--simple") == 0)
		bubble_sort(s);
	else if (ft_strcmp(model, "--medium") == 0)
		chunk_sort(s);
	else if (ft_strcmp(model, "--complex") == 0)
		radix_sort(s);
}

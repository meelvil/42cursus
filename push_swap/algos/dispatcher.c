/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatcher.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 13:42:06 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/08 13:32:18 by mbou-ani         ###   ########.fr       */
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
		radix_sort(s);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flags.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 08:59:57 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/07 15:59:35 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"
#include <stdlib.h>

static int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i])
	{
		if (s1[i] != s2[i])
			return (s1[i] - s2[i]);
		i++;
	}
	return (s1[i] - s2[i]);
}

char	*is_known_model(char *model, float disorder)
{
	if (ft_strcmp(model, "--simple") == 0)
		return (SIMPLE);
	else if (ft_strcmp(model, "--medium") == 0)
		return (MEDIUM);
	else if (ft_strcmp(model, "--complex") == 0)
		return (COMPLEX);
	else if (ft_strcmp(model, "--adaptive") == 0)
	{
		if (disorder < 0.2)
			return (SIMPLE);
		else if (disorder < 0.5)
			return (MEDIUM);
		else
			return (COMPLEX);
	}
	else
		return (NULL);
}

int	is_flag(char *argument)
{
	return (argument[0] == '-' && argument[1] == '-');
}

int	parse_flags(int argc, char *argv[], char **model)
{
	int	i;
	int	found;

	i = 1;
	found = 0;
	while (i < argc)
	{
		if (is_flag(argv[i]))
		{
			if (found)
				return (errors(), 0);
			found = 1;
			if (!is_known_model(argv[i], 0))
				return (errors(), 0);
			*model = argv[i];
		}
		i++;
	}
	return (1);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flags.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 08:59:57 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/11 14:58:03 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"
#include <stdlib.h>

int	is_flag(char *argument)
{
	return (argument[0] == '-' && argument[1] == '-');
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
	else if (ft_strcmp(model, "--bench") == 0)
		return (BENCH);
	else
		return (NULL);
}

char	*strategy_name(char *flag)
{
	if (ft_strcmp(flag, SIMPLE) == 0)
		return ("Simple");
	if (ft_strcmp(flag, MEDIUM) == 0)
		return ("Medium");
	if (ft_strcmp(flag, COMPLEX) == 0)
		return ("Complex");
	return ("Adaptive");
}

static int	set_flag(char *flag, char **model, int *bench, int *strategies)
{
	if (!is_known_model(flag, 0.0))
		return (errors(), 0);
	if (ft_strcmp(flag, BENCH) == 0)
	{
		if (*bench)
			return (errors(), 0);
		*bench = 1;
	}
	else
	{
		if ((*strategies)++ > 0)
			return (errors(), 0);
		*model = flag;
	}
	return (1);
}

int	parse_flags(int argc, char *argv[], char **model, int *bench)
{
	int	i;
	int	strategies;

	i = 1;
	strategies = 0;
	while (i < argc)
	{
		if (is_flag(argv[i])
			&& !set_flag(argv[i], model, bench, &strategies))
			return (0);
		i++;
	}
	return (1);
}

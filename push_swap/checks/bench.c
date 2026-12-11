/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 09:56:24 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/11 13:25:49 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"
#include "../includes/push_swap.h"

void	show_disorder(float disorder)
{
	int	decimal;

	decimal = (int)(disorder * 10000.0 + 0.5);
	ft_printf("[bench] disorder: %d.", decimal / 100);
	if (decimal % 100 < 10)
		ft_printf("0");
	ft_printf("%d%%\n", decimal % 100);
}

void	show_strategy(char *flag, char *complexity)
{
	ft_printf("[bench] %s / %s\n", strategy_name(flag), complexity);
}

void	show_totalops(t_stacks *s)
{
	ft_printf("[bench] total_ops: %d\n", calc_op(s));
}

void	show_allops(t_stacks *s)
{
	ft_printf("[bench] sa: %d sb: %d ss: %d pa: %d pb : %d\n",
		s->ops[OP_SA], s->ops[OP_SB], s->ops[OP_SS], s->ops[OP_PA],
		s->ops[OP_PB]);
	ft_printf("[bench] ra: %d rb: %d rr: %d rra: %d rrb : %d rrr : %d\n",
		s->ops[OP_RA], s->ops[OP_RB], s->ops[OP_RR], s->ops[OP_RRA],
		s->ops[OP_RRB], s->ops[OP_RRR]);
}

void	print_bench(t_stacks *s, char *flag, char *complexity, float disorder)
{
	show_disorder(disorder);
	show_strategy(flag, complexity);
	show_totalops(s);
	show_allops(s);
}

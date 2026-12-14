/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edolemai <edolemai@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 09:56:24 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/13 12:56:48 by edolemai         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "../includes/push_swap.h"

#define VIOLET "\033[38;5;99m"
#define GOLD "\033[38;5;220m"
#define RESET "\033[0m"

static void	put_str_err(char *str)
{
	int	len;

	len = 0;
	while (str[len])
		len++;
	write(2, str, len);
}

static void	put_nbr_err(long nb)
{
	char	c;

	if (nb > 9)
		put_nbr_err(nb / 10);
	c = nb % 10 + '0';
	write(2, &c, 1);
}

static void	put_line_err(char *before, long nb, char *after)
{
	put_str_err(VIOLET);
	put_str_err(before);
	put_str_err(GOLD);
	put_nbr_err(nb);
	put_str_err(after);
}

static void	show_allops(t_stacks *s)
{
	put_line_err("[bench] sa: ", s->ops[OP_SA], " ");
	put_line_err("sb: ", s->ops[OP_SB], " ");
	put_line_err("ss: ", s->ops[OP_SS], " ");
	put_line_err("pa: ", s->ops[OP_PA], " ");
	put_line_err("pb: ", s->ops[OP_PB], "\n");
	put_line_err("[bench] ra: ", s->ops[OP_RA], " ");
	put_line_err("rb: ", s->ops[OP_RB], " ");
	put_line_err("rr: ", s->ops[OP_RR], " ");
	put_line_err("rra: ", s->ops[OP_RRA], " ");
	put_line_err("rrb: ", s->ops[OP_RRB], " ");
	put_line_err("rrr: ", s->ops[OP_RRR], "\n");
}

void	print_bench(t_stacks *s, char *flag, char *complexity, float disorder)
{
	int	decimal;

	decimal = (int)(disorder * 10000.0 + 0.5);
	put_line_err("[bench] disorder: ", decimal / 100, ".");
	if (decimal % 100 < 10)
		put_str_err("0");
	put_line_err("", decimal % 100, "%\n");
	put_str_err(VIOLET "[bench] strategy: " GOLD);
	put_str_err(strategy_name(flag));
	put_str_err(" / ");
	put_str_err(complexity);
	put_line_err("\n[bench] total_ops: ", calc_op(s), "\n");
	show_allops(s);
	put_str_err(RESET);
}

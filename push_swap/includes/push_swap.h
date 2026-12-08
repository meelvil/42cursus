/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:30:29 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/08 13:43:14 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# define SIMPLE "--simple"
# define MEDIUM "--medium"
# define COMPLEX "--complex"
# define ADAPTIVE "--adaptive"
# define BENCH "--bench"

typedef enum operation
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR,
	OP_TOTAL
}	t_op;

typedef struct s_stacks
{
	int	a[4096];
	int	b[4096];
	int	size_a;
	int	size_b;
	int	ops[OP_TOTAL];
}	t_stacks;

void	bubble_sort(t_stacks *s);
void	radix_sort(t_stacks *s);
void	index_ranking(t_stacks *s);
int		*parse_stacks(t_stacks *s, int argc, char *argv[]);
int		parse_flags(int argc, char *argv[], char **model);
int		is_flag(char *argument);
int		ft_strcmp(char *s1, char *s2);
float	compute_disorder(t_stacks *s);
char	*is_known_model(char *model, float disorder);
void	errors(void);
void	shift_left(int *stack, int size);
void	shift_right(int *stack, int size);
void	dispatcher(t_stacks *s, char *model);
void	sa(t_stacks *s);
void	sb(t_stacks *s);
void	ss(t_stacks *s);
void	pa(t_stacks *s);
void	pb(t_stacks *s);
void	ra(t_stacks *s);
void	rb(t_stacks *s);
void	rr(t_stacks *s);
void	rra(t_stacks *s);
void	rrb(t_stacks *s);
void	rrr(t_stacks *s);
void	put_op(t_stacks *s, t_op operation, char *name);
int		calc_op(t_stacks *s);

#endif

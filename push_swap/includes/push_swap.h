/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbou-ani <mbou-ani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:30:29 by mbou-ani          #+#    #+#             */
/*   Updated: 2026/12/14 11:31:12 by mbou-ani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>

# define SIMPLE "--simple"
# define MEDIUM "--medium"
# define COMPLEX "--complex"
# define ADAPTIVE "--adaptive"
# define BENCH "--bench"

# ifndef CAPACITY
#  define CAPACITY 4096
# endif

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
}		t_op;

typedef struct s_stacks
{
	int	a[CAPACITY];
	int	b[CAPACITY];
	int	size_a;
	int	size_b;
	int	ops[OP_TOTAL];
}		t_stacks;

void	bubble_sort(t_stacks *s, int bench);
void	chunk_sort(t_stacks *s, int bench);
void	radix_sort(t_stacks *s, int bench);
void	index_ranking(t_stacks *s);
int		*parse_stacks(t_stacks *s, int argc, char *argv[]);
int		parse_flags(int argc, char *argv[], char **model, int *bench);
int		is_flag(char *argument);
int		ft_strcmp(char *s1, char *s2);
float	compute_disorder(t_stacks *s);
char	*is_known_model(char *model, float disorder);
void	errors(void);
void	shift_left(int *stack, int size);
void	shift_right(int *stack, int size);
char	*dispatcher(t_stacks *s, char *model, float disorder);
void	sa(t_stacks *s, int print);
void	sb(t_stacks *s, int print);
void	ss(t_stacks *s, int print);
void	pa(t_stacks *s, int print);
void	pb(t_stacks *s, int print);
void	ra(t_stacks *s, int print);
void	rb(t_stacks *s, int print);
void	rr(t_stacks *s, int print);
void	rra(t_stacks *s, int print);
void	rrb(t_stacks *s, int print);
void	rrr(t_stacks *s, int print);
void	put_op(t_stacks *s, t_op operation, char *name);
int		calc_op(t_stacks *s);
int		execute_instruction(t_stacks *s, char *instruction);
void	print_bench(t_stacks *s, char *flag, char *complexity, float disorder);
char	*strategy_name(char *flag);
void	sort_three(t_stacks *s, int bench);
void	sort_five(t_stacks *s, int bench);

#endif

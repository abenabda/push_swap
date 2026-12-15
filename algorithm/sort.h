/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Codex <codex@openai.com>                   #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:30:00 by Codex             #+#    #+#             */
/*   Updated: 2026/12/15 16:30:00 by Codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SORT_H
# define SORT_H

# include "../push_swap.h"

typedef enum e_move
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR
}	t_move;

typedef struct s_sort
{
	t_node			*a;
	t_node			*b;
	unsigned long	counts[11];
	double			disorder;
	int				strategy;
}	t_sort;

int		stack_size(t_node *stack);
int		stack_sorted(t_node *stack);
void	assign_ranks(t_node *stack);
int		rank_position(t_node *stack, int rank);
void	sort_move(t_sort *sort, t_move move);
void	sort_simple(t_sort *sort);
void	sort_medium(t_sort *sort);
void	bench_report(t_sort *sort);
double	sort_disorder(t_node *stack);

#endif

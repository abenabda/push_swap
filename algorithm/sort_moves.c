/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_moves.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Codex <codex@openai.com>                   #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:30:00 by Codex             #+#    #+#             */
/*   Updated: 2026/12/15 16:30:00 by Codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sort.h"

static void	move_single(t_sort *sort, t_move move)
{
	if (move == SA)
		sa(&sort->a);
	else if (move == SB)
		sb(&sort->b);
	else if (move == PA)
		pa(&sort->a, &sort->b);
	else if (move == PB)
		pb(&sort->a, &sort->b);
	else if (move == RA)
		ra(&sort->a);
	else if (move == RB)
		rb(&sort->b);
	else if (move == RRA)
		rra(&sort->a);
	else if (move == RRB)
		rrb(&sort->b);
}

void	sort_move(t_sort *sort, t_move move)
{
	t_node	*stack;

	if (move < SA || move > RRR || move == SS || move == RR || move == RRR)
		return ;
	stack = sort->a;
	if (move == SB || move == PA || move == RB || move == RRB)
		stack = sort->b;
	if (!stack)
		return ;
	if (move != PA && move != PB && !stack->next)
		return ;
	move_single(sort, move);
	sort->counts[move]++;
}

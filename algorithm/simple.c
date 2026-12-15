/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Codex <codex@openai.com>                   #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:30:00 by Codex             #+#    #+#             */
/*   Updated: 2026/12/15 16:30:00 by Codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sort.h"

static void	rotate_minimum(t_sort *sort, int rank, int size)
{
	int	position;

	position = rank_position(sort->a, rank);
	if (position <= size / 2)
	{
		while (position-- > 0)
			sort_move(sort, RA);
	}
	else
	{
		position = size - position;
		while (position-- > 0)
			sort_move(sort, RRA);
	}
}

void	sort_simple(t_sort *sort)
{
	int	size;
	int	rank;

	size = stack_size(sort->a);
	rank = 0;
	while (size > 1 && !stack_sorted(sort->a))
	{
		rotate_minimum(sort, rank++, size--);
		sort_move(sort, PB);
	}
	while (sort->b)
		sort_move(sort, PA);
}

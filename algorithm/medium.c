/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Codex <codex@openai.com>                   #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:30:00 by Codex             #+#    #+#             */
/*   Updated: 2026/12/15 16:30:00 by Codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sort.h"

static int	chunk_width(int size)
{
	int	width;

	width = 1;
	while (width < size / width || (width == size / width
			&& size % width != 0))
		width++;
	return (width);
}

static void	push_chunks(t_sort *sort, int size, int width)
{
	int	limit;
	int	remaining;
	int	chunk;

	limit = 0;
	remaining = size;
	while (remaining > 0)
	{
		chunk = width;
		if (chunk > remaining)
			chunk = remaining;
		limit += chunk;
		remaining -= chunk;
		while (chunk > 0)
		{
			if (sort->a->index < limit)
			{
				sort_move(sort, PB);
				chunk--;
			}
			else
				sort_move(sort, RA);
		}
	}
}

static void	pull_maximum(t_sort *sort, int rank, int size)
{
	int	position;

	position = rank_position(sort->b, rank);
	if (position <= size / 2)
	{
		while (position-- > 0)
			sort_move(sort, RB);
	}
	else
	{
		position = size - position;
		while (position-- > 0)
			sort_move(sort, RRB);
	}
	sort_move(sort, PA);
}

void	sort_medium(t_sort *sort)
{
	int	size;

	if (stack_sorted(sort->a))
		return ;
	size = stack_size(sort->a);
	push_chunks(sort, size, chunk_width(size));
	while (size > 0)
	{
		pull_maximum(sort, size - 1, size);
		size--;
	}
}

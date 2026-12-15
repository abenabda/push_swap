/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 18:18:00 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/15 18:18:00 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	chunk_width(int size)
{
	int	root;

	root = 1;
	while (root <= size / root)
		root++;
	return (2 * (root - 1));
}

static void	push_chunks(t_node **a, t_node **b, int size, int *count)
{
	int	width;
	int	end;
	int	pushed;

	width = chunk_width(size);
	end = width;
	pushed = 0;
	while (pushed < size)
	{
		if ((*a)->index < end)
		{
			pb(a, b, count);
			pushed++;
			if ((*b)->index < end - width / 2)
				rb(b, count);
			if (pushed == end)
				end += width;
		}
		else
			ra(a, count);
	}
}

static void	bring_max(t_node **b, int size, int *count)
{
	int	moves;

	moves = distance_to(*b, size - 1, size);
	while (moves > 0)
	{
		rb(b, count);
		moves--;
	}
	while (moves < 0)
	{
		rrb(b, count);
		moves++;
	}
}

void	medium_sort(t_node **a, t_node **b, int size, int *count)
{
	push_chunks(a, b, size, count);
	while (*b)
	{
		bring_max(b, size, count);
		pa(a, b, count);
		size--;
	}
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 18:18:00 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/15 18:18:00 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	sort_small(t_node **a, int *count)
{
	int	first;
	int	second;
	int	last;

	first = (*a)->index;
	second = (*a)->next->index;
	last = ft_lstlast(*a)->index;
	if ((*a)->next->next)
	{
		if (first > second && first > last)
			ra(a, count);
		else if (second > first && second > last)
			rra(a, count);
	}
	if ((*a)->index > (*a)->next->index)
		sa(a, count);
}

static int	needs_grouping(t_node *head, int size)
{
	t_node		*node;
	int			rank;
	int			steps;
	long long	budget;

	node = head;
	rank = 0;
	budget = 8LL * size;
	while (rank < size - 3 && budget >= 0)
	{
		steps = 0;
		while (node->index != rank)
		{
			if (node->index > rank)
				steps++;
			node = node->next;
			if (!node)
				node = head;
		}
		if (steps > (size - rank) / 2)
			steps = size - rank - steps;
		budget -= steps;
		rank++;
	}
	return (budget < 0);
}

static void	group_ranks(t_node **a, t_node **b, int size, int *count)
{
	int	bit;

	bit = 0;
	while (((size - 1) >> bit) >= 32)
		bit++;
	radix_sort(a, b, bit, count);
}

static void	bring_min(t_node **a, int rank, int size, int *count)
{
	int	moves;

	moves = distance_to(*a, rank, size);
	while (moves > 0)
	{
		ra(a, count);
		moves--;
	}
	while (moves < 0)
	{
		rra(a, count);
		moves++;
	}
}

void	simple_sort(t_node **a, t_node **b, int size, int *count)
{
	int	rank;

	if (needs_grouping(*a, size))
		group_ranks(a, b, size, count);
	rank = 0;
	while (size > 3 && !is_sorted(*a))
	{
		bring_min(a, rank, size, count);
		if (is_sorted(*a))
			break ;
		pb(a, b, count);
		rank++;
		size--;
	}
	if (size <= 3)
		sort_small(a, count);
	while (*b)
		pa(a, b, count);
}

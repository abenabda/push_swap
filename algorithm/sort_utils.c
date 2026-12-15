/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 18:18:00 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/15 18:18:00 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	set_indexes(t_node *a)
{
	t_node	*current;
	t_node	*compare;
	int		size;

	size = 0;
	current = a;
	while (current)
	{
		compare = a;
		while (compare)
		{
			if (compare->value < current->value)
				current->index++;
			compare = compare->next;
		}
		size++;
		current = current->next;
	}
	return (size);
}

int	distance_to(t_node *stack, int rank, int size)
{
	int	pos;

	pos = 0;
	while (stack && stack->index != rank)
	{
		stack = stack->next;
		pos++;
	}
	if (pos > size / 2)
		return (pos - size);
	return (pos);
}

int	is_sorted(t_node *stack)
{
	while (stack && stack->next)
	{
		if (stack->value > stack->next->value)
			return (0);
		stack = stack->next;
	}
	return (1);
}

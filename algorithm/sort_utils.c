/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Codex <codex@openai.com>                   #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:30:00 by Codex             #+#    #+#             */
/*   Updated: 2026/12/15 16:30:00 by Codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sort.h"

int	stack_size(t_node *stack)
{
	int	size;

	size = 0;
	while (stack)
	{
		size++;
		stack = stack->next;
	}
	return (size);
}

int	stack_sorted(t_node *stack)
{
	while (stack && stack->next)
	{
		if (stack->value > stack->next->value)
			return (0);
		stack = stack->next;
	}
	return (1);
}

void	assign_ranks(t_node *stack)
{
	t_node	*current;
	t_node	*other;

	current = stack;
	while (current)
	{
		current->index = 0;
		other = stack;
		while (other)
		{
			if (other->value < current->value)
				current->index++;
			other = other->next;
		}
		current = current->next;
	}
}

int	rank_position(t_node *stack, int rank)
{
	int	position;

	position = 0;
	while (stack && stack->index != rank)
	{
		position++;
		stack = stack->next;
	}
	return (position);
}

double	sort_disorder(t_node *stack)
{
	t_node			*other;
	unsigned long	pairs;
	unsigned long	mistakes;

	pairs = 0;
	mistakes = 0;
	while (stack)
	{
		other = stack->next;
		while (other)
		{
			pairs++;
			if (stack->value > other->value)
				mistakes++;
			other = other->next;
		}
		stack = stack->next;
	}
	if (!pairs)
		return (0.0);
	return ((double)mistakes / pairs);
}

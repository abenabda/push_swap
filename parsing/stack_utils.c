/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 19:32:03 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/08 16:38:00 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

t_node	*create_node(int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->value = value;
	node->index = 0;
	node->next = NULL;
	return (node);
}

int	has_duplicate(t_node *stack, int value)
{
	while (stack)
	{
		if (stack->value == value)
			return (1);
		stack = stack->next;
	}
	return (0);
}

int	is_a_command(char *split, int *flags)
{
	if (ft_strncmp(split, "--simple", sizeof("--simple")) == 0)
		flags[SIMPLE]++;
	else if (ft_strncmp(split, "--medium", sizeof("--medium")) == 0)
		flags[MEDIUM]++;
	else if (ft_strncmp(split, "--complex", sizeof("--complex")) == 0)
		flags[COMPLEX]++;
	else if (ft_strncmp(split, "--adaptive", sizeof("--adaptive")) == 0)
		flags[ADAPTIVE]++;
	else if (ft_strncmp(split, "--bench", sizeof("--bench")) == 0)
		flags[BENCH]++;
	else
		return (0);
	return (1);
}

int	stack_add_back(t_node **stack, int value)
{
	t_node	*node;
	t_node	*last;

	node = create_node(value);
	if (!node)
		return (0);
	if (!(*stack))
	{
		*stack = node;
		return (1);
	}
	last = *stack;
	while (last->next)
		last = last->next;
	last->next = node;
	return (1);
}

void	free_stack(t_node **lst)
{
	t_node	*tmp;

	while (*lst)
	{
		tmp = (*lst)->next;
		free(*lst);
		*lst = tmp;
	}
}

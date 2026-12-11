/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:40:39 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/08 15:42:19 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

float  compute_disorder(t_node *a)
{
    t_node  *current;
    t_node  *compare;
    int     mistakes;
    int     total_pairs;

    mistakes = 0;
    total_pairs = 0;
    current = a;
    while (current)
    {
        compare = current->next;
        while (compare)
        {
            total_pairs++;
            if (current->value > compare->value)
                mistakes++;
            compare = compare->next;
        }
        current = current->next;
    }
    if (total_pairs == 0)
        return (0.0);
    return ((float)mistakes / total_pairs);
}

void	push(t_node **from_stack, t_node **to_stack)
{
	t_node	*tmp_mv;

	if (!from_stack || !to_stack || !(*from_stack))
		return ;
	tmp_mv = *from_stack;
	*from_stack = tmp_mv->next;
	tmp_mv->next = NULL;
	ft_lstadd_front(to_stack, tmp_mv);
}

void    rotate(t_node **stack)
{
    t_node *tmp;

    if (!stack || !(*stack) || !(*stack)->next)
        return ;
    tmp = *stack;
    *stack = tmp->next;
    tmp->next = NULL;
    ft_lstadd_back(stack, tmp);
}

void    swap(t_node **stack)
{
    t_node  *first;
    t_node  *second;

    if (!stack || !(*stack) || !(*stack)->next)
        return ;
    first = *stack;
    second = first->next;
    first->next = second->next;
    second->next = first;
    *stack = second;
}
void    reverse_rotate(t_node **stack)
{
    t_node  *last;
    t_node  *second_last;

    if (!stack || !(*stack) || !(*stack)->next)
        return ;
    second_last = *stack;
    while (second_last->next->next)
        second_last = second_last->next;
    last = second_last->next;
    second_last->next = NULL;
    last->next = *stack;
    *stack = last;
}
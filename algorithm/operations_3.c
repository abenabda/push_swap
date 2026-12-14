/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_3.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:12:23 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/14 17:12:24 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void rra(t_node **a)
{
    if (!a || !(*a) || !(*a)->next)
        return ;
    reverse_rotate(a);
    ft_printf("rra\n");
}

void rrb (t_node **b)
{
    if (!b || !(*b) || !(*b)->next)
        return ;
    reverse_rotate(b);
    ft_printf("rrb\n");
}

void rrr (t_node **a, t_node **b)
{
    if (!a || !b)
        return ;
    if (!(*a) || !(*a)->next || !(*b) || !(*b)->next)
        return ;
    reverse_rotate(a);
    reverse_rotate(b);
    ft_printf("rrr\n");
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:12:20 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/14 17:12:21 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void sa(t_node **a)
{
    if (!a || !(*a) || !(*a)->next)
        return ;
    swap(a);
    ft_printf("sa\n");
}

void sb (t_node **b)
{
    if (!b || !(*b) || !(*b)->next)
        return ;
    swap(b);
    ft_printf("sb\n");
}

void ss(t_node **a, t_node **b)
{
    if (!a || !b)
        return ;
    if (!(*a) || !(*a)->next || !(*b) || !(*b)->next)
        return ;
    swap(a);
    swap(b);
    ft_printf("ss\n");
}
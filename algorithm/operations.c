/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:37:57 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/08 16:04:46 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void pa(t_node **a, t_node **b)
{
    if (!a || !b || !(*b))
        return ;
    push(b, a);
    ft_printf("pa\n");
}

void pb(t_node **a, t_node **b)
{
    if (!a || !b || !(*a))
        return ;
    push(a, b);
    ft_printf("pb\n");
}

void ra(t_node **a)
{
    if (!a || !(*a))
        return ;
    rotate(a);
    ft_printf("ra\n");
}

void rb(t_node **b)
{
    if (!b || !(*b))
        return ;
    rotate(b);
    ft_printf("rb\n");
}

void rr(t_node **a, t_node **b)
{
    if (!a || !b)
        return ;
    if ((!*a || !(*a)->next) && (!*b || !(*b)->next))
        return ;
    rotate(a);
    rotate(b);
    ft_printf("rr\n");
}

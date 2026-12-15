/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 18:18:00 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/15 18:18:00 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	sa(t_node **a, int *count)
{
	if (!a || !(*a) || !(*a)->next)
		return ;
	swap(a);
	count[SA]++;
	ft_printf("sa\n");
}

void	sb(t_node **b, int *count)
{
	if (!b || !(*b) || !(*b)->next)
		return ;
	swap(b);
	count[SB]++;
	ft_printf("sb\n");
}

void	ss(t_node **a, t_node **b, int *count)
{
	if (!a || !b)
		return ;
	if ((!*a || !(*a)->next) && (!*b || !(*b)->next))
		return ;
	swap(a);
	swap(b);
	count[SS]++;
	ft_printf("ss\n");
}

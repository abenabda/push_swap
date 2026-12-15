/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_3.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 18:18:00 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/15 18:18:00 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	rra(t_node **a, int *count)
{
	if (!a || !(*a) || !(*a)->next)
		return ;
	reverse_rotate(a);
	count[RRA]++;
	ft_printf("rra\n");
}

void	rrb(t_node **b, int *count)
{
	if (!b || !(*b) || !(*b)->next)
		return ;
	reverse_rotate(b);
	count[RRB]++;
	ft_printf("rrb\n");
}

void	rrr(t_node **a, t_node **b, int *count)
{
	if (!a || !b)
		return ;
	if ((!*a || !(*a)->next) && (!*b || !(*b)->next))
		return ;
	reverse_rotate(a);
	reverse_rotate(b);
	count[RRR]++;
	ft_printf("rrr\n");
}

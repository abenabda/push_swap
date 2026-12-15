/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 18:18:00 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/15 18:18:00 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	complex_sort(t_node **a, t_node **b, int size, int *count)
{
	int	bit;
	int	left;

	bit = 0;
	while (((size - 1) >> bit) && !is_sorted(*a))
	{
		left = size;
		while (left > 0)
		{
			if (((*a)->index >> bit) & 1)
				ra(a, count);
			else
				pb(a, b, count);
			left--;
		}
		while (*b)
			pa(a, b, count);
		bit++;
	}
}

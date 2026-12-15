/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:44:24 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/08 16:48:20 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	init_input(int *flags, int *count)
{
	ft_bzero(flags, sizeof(int) * 5);
	ft_bzero(count, sizeof(int) * 11);
}

static int	choose_strategy(int *flags, double disorder)
{
	if (flags[SIMPLE])
		return (SIMPLE);
	if (flags[MEDIUM])
		return (MEDIUM);
	if (flags[COMPLEX])
		return (COMPLEX);
	flags[ADAPTIVE] = 1;
	if (disorder < 0.2)
		return (SIMPLE);
	if (disorder < 0.5)
		return (MEDIUM);
	return (COMPLEX);
}

static void	run_sort(t_node **a, t_node **b, int *flags, int *count)
{
	double	disorder;
	int		strategy;
	int		size;

	disorder = compute_disorder(*a);
	strategy = choose_strategy(flags, disorder);
	if (disorder != 0)
	{
		size = set_indexes(*a);
		if (size <= 3)
			sort_small(a, count);
		else if (strategy == SIMPLE)
			simple_sort(a, b, size, count);
		else if (strategy == MEDIUM)
			medium_sort(a, b, size, count);
		else
			complex_sort(a, b, size, count);
	}
	if (flags[BENCH])
		print_bench(disorder, strategy, flags[ADAPTIVE], count);
}

int	main(int argc, char **argv)
{
	int		flags[5];
	int		count[11];
	t_node	*a;
	t_node	*b;

	a = NULL;
	b = NULL;
	if (argc < 2)
		return (0);
	init_input(flags, count);
	if (!parsing_input(argv + 1, argc - 1, &a, flags))
	{
		free_stack(&a);
		write(2, "Error\n", 6);
		return (1);
	}
	run_sort(&a, &b, flags, count);
	free_stack(&a);
	free_stack(&b);
	return (0);
}

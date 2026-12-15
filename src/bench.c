/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 18:18:00 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/15 18:18:00 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	print_disorder(double disorder)
{
	int	percent;

	percent = (int)(disorder * 10000 + 0.5);
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(percent / 100, 2);
	ft_putchar_fd('.', 2);
	if (percent % 100 < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd(percent % 100, 2);
	ft_putendl_fd("%", 2);
}

static void	print_strategy(int strategy, int adaptive)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	if (adaptive)
		ft_putstr_fd("Adaptive", 2);
	else if (strategy == SIMPLE)
		ft_putstr_fd("Simple", 2);
	else if (strategy == MEDIUM)
		ft_putstr_fd("Medium", 2);
	else
		ft_putstr_fd("Complex", 2);
	if (strategy == SIMPLE)
		ft_putendl_fd(" / O(n^2)", 2);
	else if (strategy == MEDIUM)
		ft_putendl_fd(" / O(n sqrt(n))", 2);
	else
		ft_putendl_fd(" / O(n log n)", 2);
}

static void	print_count(char *name, int count)
{
	ft_putstr_fd(name, 2);
	ft_putnbr_fd(count, 2);
}

static void	print_operations(int *count)
{
	print_count("[bench] sa: ", count[SA]);
	print_count("  sb: ", count[SB]);
	print_count("  ss: ", count[SS]);
	print_count("  pa: ", count[PA]);
	print_count("  pb: ", count[PB]);
	print_count("\n[bench] ra: ", count[RA]);
	print_count("  rb: ", count[RB]);
	print_count("  rr: ", count[RR]);
	print_count("  rra: ", count[RRA]);
	print_count("  rrb: ", count[RRB]);
	print_count("  rrr: ", count[RRR]);
	ft_putchar_fd('\n', 2);
}

void	print_bench(double disorder, int strategy, int adaptive, int *count)
{
	int	i;
	int	total;

	i = 0;
	total = 0;
	while (i < 11)
		total += count[i++];
	print_disorder(disorder);
	print_strategy(strategy, adaptive);
	print_count("[bench] total_ops: ", total);
	ft_putchar_fd('\n', 2);
	print_operations(count);
}

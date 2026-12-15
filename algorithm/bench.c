/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Codex <codex@openai.com>                   #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:30:00 by Codex             #+#    #+#             */
/*   Updated: 2026/12/15 16:30:00 by Codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sort.h"

static void	put_count(unsigned long count)
{
	char	digit;

	if (count >= 10)
		put_count(count / 10);
	digit = '0' + count % 10;
	write(2, &digit, 1);
}

static void	put_metric(char *name, unsigned long count)
{
	ft_putstr_fd(name, 2);
	put_count(count);
	write(2, "\n", 1);
}

static void	bench_counts(t_sort *sort)
{
	put_metric("[bench] sa: ", sort->counts[SA]);
	put_metric("[bench] sb: ", sort->counts[SB]);
	put_metric("[bench] ss: ", sort->counts[SS]);
	put_metric("[bench] pa: ", sort->counts[PA]);
	put_metric("[bench] pb: ", sort->counts[PB]);
	put_metric("[bench] ra: ", sort->counts[RA]);
	put_metric("[bench] rb: ", sort->counts[RB]);
	put_metric("[bench] rr: ", sort->counts[RR]);
	put_metric("[bench] rra: ", sort->counts[RRA]);
	put_metric("[bench] rrb: ", sort->counts[RRB]);
	put_metric("[bench] rrr: ", sort->counts[RRR]);
}

void	bench_report(t_sort *sort)
{
	unsigned long	percent;
	unsigned long	total;
	int				i;

	percent = (unsigned long)(sort->disorder * 10000.0 + 0.5);
	ft_putstr_fd("[bench] disorder: ", 2);
	put_count(percent / 100);
	write(2, ".", 1);
	if (percent % 100 < 10)
		write(2, "0", 1);
	put_count(percent % 100);
	ft_putstr_fd("%\n[bench] strategy: ", 2);
	if (sort->strategy == 0)
		ft_putstr_fd("simple O(n^2)\n", 2);
	else
		ft_putstr_fd("medium O(n*sqrt(n))\n", 2);
	total = 0;
	i = -1;
	while (++i < 11)
		total += sort->counts[i];
	put_metric("[bench] total: ", total);
	bench_counts(sort);
}

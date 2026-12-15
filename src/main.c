/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Codex <codex@openai.com>                   #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:30:00 by Codex             #+#    #+#             */
/*   Updated: 2026/12/15 16:30:00 by Codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../algorithm/sort.h"

static int	select_strategy(int *flags, t_sort *sort)
{
	if (flags[2] || flags[3] || (flags[0] && flags[1]))
		return (0);
	sort->strategy = 1;
	if (flags[0])
		sort->strategy = 0;
	return (1);
}

static int	input_error(t_sort *sort)
{
	free_stack(&sort->a);
	free_stack(&sort->b);
	write(2, "Error\n", 6);
	return (1);
}

int	main(int argc, char **argv)
{
	t_sort	sort;
	int		flags[5];

	ft_bzero(&sort, sizeof(sort));
	ft_bzero(flags, sizeof(flags));
	if (argc < 2)
		return (0);
	if (!parsing_input(argv + 1, argc - 1, &sort.a, flags)
		|| !select_strategy(flags, &sort) || !sort.a)
		return (input_error(&sort));
	sort.disorder = sort_disorder(sort.a);
	assign_ranks(sort.a);
	if (sort.strategy == 0)
		sort_simple(&sort);
	else
		sort_medium(&sort);
	if (flags[4])
		bench_report(&sort);
	free_stack(&sort.a);
	free_stack(&sort.b);
	return (0);
}

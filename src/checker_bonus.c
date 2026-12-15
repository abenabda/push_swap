/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 18:32:00 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/15 18:32:00 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"
#include "../get_next_line/get_next_line_bonus.h"

static int	move_both(char *line, t_node **a, t_node **b)
{
	if (!ft_strncmp(line, "ss\n", 4))
	{
		swap(a);
		swap(b);
	}
	else if (!ft_strncmp(line, "rr\n", 4))
	{
		rotate(a);
		rotate(b);
	}
	else if (!ft_strncmp(line, "rrr\n", 5))
	{
		reverse_rotate(a);
		reverse_rotate(b);
	}
	else
		return (0);
	return (1);
}

static int	apply_move(char *line, t_node **a, t_node **b)
{
	if (!ft_strncmp(line, "sa\n", 4))
		swap(a);
	else if (!ft_strncmp(line, "sb\n", 4))
		swap(b);
	else if (!ft_strncmp(line, "pa\n", 4))
		push(b, a);
	else if (!ft_strncmp(line, "pb\n", 4))
		push(a, b);
	else if (!ft_strncmp(line, "ra\n", 4))
		rotate(a);
	else if (!ft_strncmp(line, "rb\n", 4))
		rotate(b);
	else if (!ft_strncmp(line, "rra\n", 5))
		reverse_rotate(a);
	else if (!ft_strncmp(line, "rrb\n", 5))
		reverse_rotate(b);
	else
		return (move_both(line, a, b));
	return (1);
}

static int	read_moves(t_node **a, t_node **b)
{
	char	*line;
	char	*stash;
	int		status;

	stash = NULL;
	status = get_next_line(0, &line, &stash);
	while (status > 0)
	{
		if (!apply_move(line, a, b))
			return (free(line), free(stash), 0);
		free(line);
		status = get_next_line(0, &line, &stash);
	}
	free(stash);
	return (status == 0);
}

static int	parse_stack(char **argv, int argc, t_node **a)
{
	int	flags[5];

	ft_bzero(flags, sizeof(flags));
	if (!parsing_input(argv, argc, a, flags))
		return (0);
	return (!flags[SIMPLE] && !flags[MEDIUM] && !flags[COMPLEX]
		&& !flags[ADAPTIVE] && !flags[BENCH]);
}

int	main(int argc, char **argv)
{
	t_node	*a;
	t_node	*b;
	int		valid;

	if (argc == 1)
		return (0);
	a = NULL;
	b = NULL;
	valid = parse_stack(argv + 1, argc - 1, &a);
	if (valid)
		valid = read_moves(&a, &b);
	if (!valid)
		ft_putendl_fd("Error", 2);
	else if (!b && is_sorted(a))
		ft_putendl_fd("OK", 1);
	else
		ft_putendl_fd("KO", 1);
	free_stack(&a);
	free_stack(&b);
	return (!valid);
}

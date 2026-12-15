/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_input.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:09:27 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/08 16:38:13 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	ft_to_int(char *s, int *out)
{
	long long	result;
	int			sign;
	int			i;

	result = 0;
	sign = 1;
	i = 0;
	if (s[i] == '-' || s[i] == '+')
	{
		if (s[i] == '-')
			sign = -1;
		i++;
	}
	while (s[i])
	{
		result = result * 10 + (s[i] - '0');
		if ((sign == 1 && result > INT_MAX)
			|| (sign == -1 && result * sign < INT_MIN))
			return (0);
		i++;
	}
	*out = (int)(result * sign);
	return (1);
}

static int	is_valid_number(char *s)
{
	int	i;

	i = 0;
	if (s[i] == '-' || s[i] == '+')
		i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

void	free_split(char **split)
{
	int	i;

	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

int	add_value(t_node **a, char **split, int *flags)
{
	int	i;
	int	value;

	if (!split[0])
		return (0);
	i = 0;
	while (split[i])
	{
		if (!is_a_command(split[i], flags))
		{
			if (!is_valid_number(split[i]) || !ft_to_int(split[i], &value)
				|| has_duplicate(*a, value) || !stack_add_back(a, value))
				return (0);
		}
		i++;
	}
	return (1);
}

int	parsing_input(char **argv, int argc, t_node **a, int *flags)
{
	char	**split;
	int		i;

	i = 0;
	while (i < argc)
	{
		split = ft_split(argv[i], ' ');
		if (!split)
			return (0);
		if (!add_value(a, split, flags))
		{
			free_split(split);
			return (0);
		}
		free_split(split);
		i++;
	}
	return (*a && flags[BENCH] <= 1 && flags[SIMPLE] + flags[MEDIUM]
		+ flags[COMPLEX] + flags[ADAPTIVE] <= 1);
}

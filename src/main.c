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

int	main(int argc, char **argv)
{
	// float disorder;
	int flags[5];
	int count[11];
	t_node *a;
	t_node *b;

	a = NULL;
	b = NULL;
	if (argc < 2)
		return (1);
	init_input(flags, count);
	if (!parsing_input(argv + 1, argc - 1, &a, flags))
	{
		free_stack(&a);
		write(2, "Error\n", 6);
		return (1);
	}
	ra(&a);
	// disorder = compute_disorder(a);
	// if(disorder != 0)
	//     function  kadir lina algo
    free_stack(&a);
    free_stack(&b);
	return (0);
}
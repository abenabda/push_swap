/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:44:24 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/07 15:43:44 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void init_input(int *flags, int *count)
{
    ft_bzero(flags, sizeof(int) * 5);
    ft_bzero(count, sizeof(int) * 11);
}

int main(int argc, char **argv)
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
    if (!parsing_input(argv + 1, argc - 1, &a))
    {
        free_stack(&a);
        write(2, "Error\n", 6);
        return (1);
    }
    // disorder = function kat7sbo
    // if(disorder != 0)
    //     function  kadir lina algo
    // if(flag[4] == 1)
    //     fucntion kadir bench

    return (0);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:10:07 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/07 15:53:09 by abenabda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "ft_printf.h"
# include "libft.h"

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
}					t_node;

//void free_stack(t_node *lst);
int	has_duplicate(t_node *stack, int value);
int	stack_add_back(t_node **stack, int value);
int	parsing_input(char **argv, int argc, t_node **a);
void	free_split(char **split);
void free_stack(t_node **lst);

#endif
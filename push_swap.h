/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenabda <abenabda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:10:07 by abenabda          #+#    #+#             */
/*   Updated: 2026/12/08 15:06:58 by abenabda         ###   ########.fr       */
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

int					has_duplicate(t_node *stack, int value);
int					stack_add_back(t_node **stack, int value);
int					parsing_input(char **argv, int argc, t_node **a, int *flags);
void				free_split(char **split);
void				free_stack(t_node **lst);
int					is_a_command(char *split, int *flags);

void 				push(t_node **from_stack, t_node  **to_stack);
void    			rotate(t_node **stack);

t_node				*ft_lstlast(t_node *lst);
void				ft_lstadd_front(t_node **lst, t_node *new);
void				ft_lstadd_back(t_node **lst, t_node *new);


#endif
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

enum e_flag
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE,
	BENCH
};

enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR
};

int					has_duplicate(t_node *stack, int value);
int					stack_add_back(t_node **stack, int value);
int					parsing_input(char **argv, int argc, t_node **a,
						int *flags);
void				free_split(char **split);
void				free_stack(t_node **lst);
int					is_a_command(char *split, int *flags);

void				push(t_node **from_stack, t_node **to_stack);
void				rotate(t_node **stack);
void				swap(t_node **stack);
void				reverse_rotate(t_node **stack);
double				compute_disorder(t_node *a);

void				pa(t_node **a, t_node **b, int *count);
void				pb(t_node **a, t_node **b, int *count);
void				sa(t_node **a, int *count);
void				sb(t_node **b, int *count);
void				ss(t_node **a, t_node **b, int *count);
void				ra(t_node **a, int *count);
void				rb(t_node **b, int *count);
void				rr(t_node **a, t_node **b, int *count);
void				rra(t_node **a, int *count);
void				rrb(t_node **b, int *count);
void				rrr(t_node **a, t_node **b, int *count);

int					is_sorted(t_node *stack);
void				sort_small(t_node **a, int *count);
int					set_indexes(t_node *a);
int					distance_to(t_node *stack, int rank, int size);
void				simple_sort(t_node **a, t_node **b, int size, int *count);
void				medium_sort(t_node **a, t_node **b, int size, int *count);
void				complex_sort(t_node **a, t_node **b, int size, int *count);
void				print_bench(double disorder, int strategy, int adaptive,
						int *count);

t_node				*ft_lstlast(t_node *lst);
void				ft_lstadd_front(t_node **lst, t_node *new);
void				ft_lstadd_back(t_node **lst, t_node *new);

#endif

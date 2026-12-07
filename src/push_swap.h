#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include "libft.h"

typedef struct s_node
{
	int				value;
	struct s_node	*next;
}	t_node;

t_node	*new_node(int value);
int		stack_add_back(t_node **stack, int value);
int		has_duplicate(t_node *stack, int value);
void	free_stack(t_node **stack);
int	    is_sorted(t_node *stack);
int	    stack_size(t_node *stack);

int		parse_args(int argc, char **argv, t_node **a);

char	**ft_split(char const *s, char c);

#endif
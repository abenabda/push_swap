#include "push_swap.h"

void init_variables(t_node *a, t_node *b, int *flags, int *count)
{
    ft_bzero(a, sizeof(t_node));
    ft_bzero(b, sizeof(t_node));
    ft_bzero(flags, sizeof(int) * 5);
    ft_bzero(count, sizeof(int) * 11);
}

int	main(int argc, char **argv)
{
	t_node	*a;
	t_node	*b;
    int flags[5];
    int count[11];

    init_variables(a, b, flags, count);
	if (argc < 2)
		return (0);
	if (!parse_args(argc - 1, argv + 1, &a))
	{
		free_stack(&a);
		write(2, "Error\n", 6);
		return (1);
	}
	if (!is_sorted(a))
		sort(&a, &b);
	free_stack(&a);
	free_stack(&b);
	return (0);
}
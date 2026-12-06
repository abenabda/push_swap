#include "push_swap.h"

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

static int	to_int(char *s, int *out)
{
	long	result;
	int		sign;
	int		i;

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
			|| (sign == -1 && -result < INT_MIN))
			return (0);
		i++;
	}
	*out = (int)(result * sign);
	return (1);
}

static void	free_split(char **split)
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

static int	add_tokens(t_node **a, char **split)
{
	int	i;
	int	value;

	if (!split[0])
		return (0);
	i = 0;
	while (split[i])
	{
		if (!is_valid_number(split[i]) || !to_int(split[i], &value)
			|| has_duplicate(*a, value) || !stack_add_back(a, value))
			return (0);
		i++;
	}
	return (1);
}

int	parse_args(int argc, char **argv, t_node **a)
{
	char	**split;
	int		i;

	i = 0;
	while (i < argc)
	{
		split = ft_split(argv[i], ' ');
		if (!split)
			return (0);
		if (!add_tokens(a, split))
		{
			free_split(split);
			return (0);
		}
		free_split(split);
		i++;
	}
	return (1);
}
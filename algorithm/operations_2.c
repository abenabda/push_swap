#include "../push_swap.h"

void sa(t_node **a)
{
    if (!a || !(*a) || !(*a)->next)
        return ;
    swap(a);
    ft_printf("sa\n");
}

void sb (t_node **b)
{
    if (!b || !(*b) || !(*b)->next)
        return ;
    swap(b);
    ft_printf("sb\n");
}

void ss(t_node **a, t_node **b)
{
    if (!a || !b)
        return ;
    if (!(*a) || !(*a)->next || !(*b) || !(*b)->next)
        return ;
    swap(a);
    swap(b);
    ft_printf("ss\n");
}
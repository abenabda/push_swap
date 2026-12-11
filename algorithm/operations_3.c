#include "../push_swap.h"

void rra(t_node **a)
{
    if (!a || !(*a) || !(*a)->next)
        return ;
    reverse_rotate(a);
    ft_printf("rra\n");
}

void rrb (t_node **b)
{
    if (!b || !(*b) || !(*b)->next)
        return ;
    reverse_rotate(b);
    ft_printf("rrb\n");
}

void rrr (t_node **a, t_node **b)
{
    if (!a || !b)
        return ;
    if (!(*a) || !(*a)->next || !(*b) || !(*b)->next)
        return ;
    reverse_rotate(a);
    reverse_rotate(b);
    ft_printf("rrr\n");
}
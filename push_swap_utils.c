#include "push_swap.h"

void    print_stack_content(void *content)
{
    int nbr;

    if (!content)
        return ;
    ft_putchar_fd('\t', 1);
    nbr = *((int *)content);
    ft_putnbr_fd(nbr, 1);
    ft_putchar_fd('\n', 1);
}

t_list   *creat_fill_stack(t_list  *stack_a, int argc, char **argv)
{
    t_list  *node;
    int     *content;
    int     i;

    i = 1;
    while (i < argc)
    {
        content = malloc(sizeof(int));
        if (!content)
            return (NULL);
        *content = ft_atoi(argv[i]);
        node = ft_lstnew(content);
        if (!node)
            return (NULL);
        ft_lstadd_back(&stack_a, node);
        i++;
    }
    return (stack_a);
}
#include "push_swap.h"

// static int	index_node(t_list *stack, int number)
// {
// 	int	index;

// 	index = 0;
// 	while (stack)
// 	{
// 		if (*((int *)(stack->content)) == number)
// 			return (index);
// 		stack = stack->next;
// 		index++;
// 	}
// 	return (-1);
// }

size_t	selection_sort(t_list **stack_a, t_list **stack_b)
{
	t_list *tmp;
	size_t	count_op;
	int	hold;
	int	value;
	int	index;
	int	size;
	int	j;

	count_op = 0;
	size = ft_lstsize(*stack_a);
	while (size)
	{
		index = 0;
		hold = *(int *)(*stack_a)->content;
		// add here
		tmp = (*stack_a)->next;
		j = 0;
		while (j < size - 1)
		{
			// add here
			value = *(int *)(tmp->content);
			if (value < hold)
			{
				hold = value;
				index = j + 1;
			}
			tmp = tmp->next;
			j++;
		}
		if (index <= size / 2)
		{
			j = 0;
			while (j < index)
			{
				rotate_a(stack_a);
				ft_putstr_fd("ra\n", 1);
				count_op++;
				j++;
			}
		}
		else
		{
			j = 0;
			while (j < size - index)
			{
				reverse_rotate_a(stack_a);
				ft_putstr_fd("rra\n", 1);
				count_op++;
				j++;
			}

		}
		push_b(stack_a, stack_b);
		ft_putstr_fd("pb\n", 1);
		count_op++;
		size--;
	}
	while (*stack_b)
	{
		push_a(stack_a, stack_b);
		ft_putstr_fd("pa\n", 1);
		count_op++;
	}
	return (count_op);
}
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


void	selection_sort(t_list **stack_a, t_list **stack_b)
{
	t_list *tmp;
	int	hold;
	int	value;
	int	index;
	int	size;
	// int	i;
	int	j;

	size = ft_lstsize(*stack_a);
	// i = 0;
	while (size)
	{
		index = 0;
		hold = *((int *)((*stack_a)->content));
		tmp = *stack_a;
		j = 0;
		while (j < size - 1)
		{
			value = *((int *)((tmp->next)->content));
			if (value < hold)
			{
				hold = value;
				index = j + 1;
			}
			tmp = tmp->next;
			j++;
		}
		// 2. rotate A until min is top
		if (index <= size / 2)
		{
			j = 0;
			while (j < index)
			{
				rotate_a(stack_a);
				j++;
			}
		}
		else
		{
			j = 0;
			while (j < size - index)
			{
				reverse_rotate_a(stack_a);
				j++;
			}

		}
		// 3. pb
		push_b(stack_a, stack_b);
		size--;
	}
	while (*stack_b)
		push_a(stack_a, stack_b);

}
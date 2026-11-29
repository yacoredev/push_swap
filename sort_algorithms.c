#include "push_swap.h"

static int	index_node(t_list *stack, int number)
{
	int	index;

	index = 0;
	while (stack)
	{
		if (*((int *)(stack->content)) == number)
			return (index);
		stack = stack->next;
		index++;
	}
	return (-1);
}

void	selection_sort(t_list **stack_a, t_list **stack_b)
{
	t_list *tmp;
	t_list *tmp2;
	int	hold;
	int	value;
	int	index;
	int	size;
	// int	i;
	int	j;

	size = ft_lstsize(stack_a);
	// tmp = *stack_a;
	// tmp2 = tmp;
	// i = 0;
	while (size)
	{
		index = 0;
		hold = *((int *)((*stack_a)->content));
		tmp = *stack_a;
		j = 0;
		while (j < size - 1)
		{
			// 1. find min + position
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

				j++;
			}

		}

		// 3. pb
		push_b(*stack_a, *stack_b);
		size--;
	}

	// tmp = *stack_b;
	while (*stack_b)
	{
		push_a(*stack_a, *stack_b);
		*stack_b = (*stack_b)->next;
	}
}

#include <stdio.h>
int main()
{
	int	arr[] = {4, 8, 5};
	int size = sizeof(arr) / sizeof(arr[0]);

	for (int i = 0; i < size; i++)
		printf("%d ", arr[i]);

	selection_sort(arr, size);
	printf("\n");

	for (int i = 0; i < size; i++)
		printf("%d ", arr[i]);
}
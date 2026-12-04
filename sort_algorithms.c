#include "push_swap.h"

// O(n^2)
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
		tmp = (*stack_a)->next;
		j = 0;
		while (j < size - 1)
		{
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


// need! more und
int	nbr_chunks(size)
{
	int	i = 1;

	while (i * i < size)
		i++;
	return (i);
}
// #include <stdio.h>
/*
	Example:
	count_range(*stack_a, 0, 3);
		return 4 ila kaynin elements fstack kamlin aw dakchi li b9a fih
		ktrutorn ch7al mn elment li khas npush f push_chunk
 */
int	count_range(t_list *stack, int min, int max)
{
	int count_elm;

	// 4....7
	count_elm = 0;
	while (stack)
	{
		if (stack->rank >= min && stack->rank <= max)
			count_elm++;
		stack = stack->next;
	}
	return (count_elm);
}

void	push_chunk(t_list **a, t_list **b, int min, int max, int count)
{
	int	push;

	push = 0;
	while (push < count)
	{
		if ((*a)->rank >= min && (*a)->rank <= max)
		{
			push_b(a, b);
			push++;
		}
		else
			rotate_a(a);
	}
}

void	push_back_to_a(t_list **a, t_list **b)
{
	while (*b)
		push_a(a, b);
}

size_t	chunk_sort(t_list **stack_a, t_list **stack_b)
{
	int min, max;
	int size = ft_lstsize(*stack_a);
	int	k = nbr_chunks(size);
	int chunk_size = (size + k - 1) / k;

	int i= 0;
	while (i < chunk_size)
	{
		min = i * k;
		max = min + k - 1;
		if (max >= size)
			max = size - 1;
		push_chunk(stack_a, stack_b, min, max, count_range(stack_a, min, max));
		i;
	}
	push_back_to_a(stack_a, stack_b);
}



int	ft_max_bit(t_list *stack_a)
{
	int	max_bit;
	int	max_rank;

	max_rank = ft_lstsize(stack_a) - 1;
	max_bit = 0;
	while (max_rank)
	{
		max_rank = max_rank >> 1;
		max_bit++;
	}
	return (max_bit);
}

size_t	radix_sort(t_list **stack_a, t_list **stack_b)
{
	size_t count_op;
    int max_bit;
	int bit;
	int size;
	int i;
	
	ft_setrank(*stack_a);
	max_bit = ft_max_bit(*stack_a);
	size = ft_lstsize(*stack_a);
	count_op = 0;
    bit = 0;
    while (bit < max_bit)
    {
		i = 0;
        while (i < size)
        {
            if (((*stack_a)->rank >> bit) & 1)
			{
				rotate_a(stack_a);
				ft_putstr_fd("ra\n", 1);
				count_op++;
			}
            else
			{
				push_b(stack_a, stack_b);
				ft_putstr_fd("pb\n", 1);
				count_op++;
			}
            i++;
        }
		while(*stack_b)
		{
			push_a(stack_a, stack_b);
			ft_putstr_fd("pa\n", 1);
			count_op++;
		}
        bit++;
    }
	return (count_op);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_utils_1.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 15:16:23 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/20 18:15:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_size(t_stack *stack)
{
	int	count;

	if (!stack)
		return (0);
	count = 0;
	while (stack)
	{
		count++;
		stack = stack->next;
	}
	return (count);
}

int	get_chunk_size(int n)
{
	int	i;

	if (n <= 0)
		return (0);
	i = 1;
	while (i * i < n)
		i++;
	return (i);
}

t_stack	*stack_init(int *arry, int len)
{
	int		i;
	t_stack	*stack_a;
	t_stack	*stack_last;

	if (!arry || len <= 0)
		return (NULL);
	stack_a = new_node(arry[0]);
	if (!stack_a)
		return (NULL);
	stack_last = stack_a;
	i = 1;
	while (i < len)
	{
		stack_last->next = new_node(arry[i]);
		if (!stack_last->next)
		{
			clean_list(&stack_a);
			return (NULL);
		}
		stack_last = stack_last->next;
		i++;
	}
	return (stack_a);
}

void	indexing(t_stack *stack_a)
{
	t_stack	*tmp;
	t_stack	*tmp1;
	int		count;

	tmp = stack_a;
	while (tmp)
	{
		tmp1 = stack_a;
		count = 0;
		while (tmp1)
		{
			if (tmp->value > tmp1->value)
				count++;
			tmp1 = tmp1->next;
		}
		tmp->rank = count;
		tmp = tmp->next;
	}
}

int	get_position(t_stack *stack, int index)
{
	t_stack	*tmp;
	int		indx;

	indx = 0;
	tmp = stack;
	while (tmp && tmp->rank != index)
	{
		indx++;
		tmp = tmp->next;
	}
	if (!tmp)
		return (-1);
	return (indx);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bring_to_top.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:25:00 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/20 18:15:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate_a(int pos, t_stack **stack_a, t_bench *bench)
{
	while (pos > 0)
	{
		ra(stack_a, bench);
		pos--;
	}
}

void	bring_to_top(t_stack **stack_a, int index, t_bench *bench)
{
	int	pos;
	int	size;
	int	i;

	if (!stack_a || !*stack_a)
		return ;
	pos = get_position(*stack_a, index);
	if (pos == -1)
		return ;
	size = stack_size(*stack_a);
	if (pos <= size / 2)
		rotate_a(pos, stack_a, bench);
	else if (pos > size / 2)
	{
		i = 0;
		while (i < (size - pos))
		{
			rra(stack_a, bench);
			i++;
		}
	}
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bring_b_to_top.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:05:34 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/20 18:15:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate_b(int pos, t_stack **stack_b, t_bench *bench)
{
	while (pos > 0)
	{
		rb(stack_b, bench);
		pos--;
	}
}

void	bring_b_to_top(t_stack **stack_b, int rank, t_bench *bench)
{
	int	size;
	int	i;
	int	pos;

	if (!stack_b || !*stack_b)
		return ;
	pos = get_position(*stack_b, rank);
	if (pos == -1)
		return ;
	size = stack_size(*stack_b);
	if (pos <= size / 2)
		rotate_b(pos, stack_b, bench);
	else if (pos > size / 2)
	{
		i = 0;
		while (i < (size - pos))
		{
			rrb(stack_b, bench);
			i++;
		}
	}
}

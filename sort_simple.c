/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:15:17 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/20 18:15:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_simple(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	int	size;
	int	count;

	if (!stack_a || !*stack_a || !stack_b)
		return ;
	indexing(*stack_a);
	size = stack_size(*stack_a);
	count = 0;
	while (count < size)
	{
		bring_to_top(stack_a, count, bench);
		pb(stack_a, stack_b, bench);
		count++;
	}
	while (*stack_b)
		pa(stack_a, stack_b, bench);
}

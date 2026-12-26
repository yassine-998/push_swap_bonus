/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:20:04 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/20 18:15:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap_top(t_stack **stack)
{
	t_stack	*first;
	t_stack	*second;

	first = *stack;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*stack = second;
}

void	sa(t_stack **stack_a, t_bench *bench)
{
	if (!stack_a || !*stack_a || !(*stack_a)->next)
		return ;
	swap_top(stack_a);
	write_operation(bench, OP_SA, "sa\n", 3);
}

void	sb(t_stack **stack_b, t_bench *bench)
{
	if (!stack_b || !*stack_b || !(*stack_b)->next)
		return ;
	swap_top(stack_b);
	write_operation(bench, OP_SB, "sb\n", 3);
}

void	ss(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	if (stack_a && *stack_a && (*stack_a)->next)
		swap_top(stack_a);
	if (stack_b && *stack_b && (*stack_b)->next)
		swap_top(stack_b);
	write_operation(bench, OP_SS, "ss\n", 3);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 18:50:30 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/20 18:15:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate_one(t_stack **stack)
{
	t_stack	*first;
	t_stack	*last;

	first = (*stack)->next;
	last = first;
	while (last->next)
		last = last->next;
	last->next = *stack;
	(*stack)->next = NULL;
	*stack = first;
}

void	ra(t_stack **stack_a, t_bench *bench)
{
	if (!stack_a || !*stack_a || !(*stack_a)->next)
		return ;
	rotate_one(stack_a);
	write_operation(bench, OP_RA, "ra\n", 3);
}

void	rb(t_stack **stack_b, t_bench *bench)
{
	if (!stack_b || !*stack_b || !(*stack_b)->next)
		return ;
	rotate_one(stack_b);
	write_operation(bench, OP_RB, "rb\n", 3);
}

void	rr(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	if (stack_a && *stack_a && (*stack_a)->next)
		rotate_one(stack_a);
	if (stack_b && *stack_b && (*stack_b)->next)
		rotate_one(stack_b);
	write_operation(bench, OP_RR, "rr\n", 3);
}

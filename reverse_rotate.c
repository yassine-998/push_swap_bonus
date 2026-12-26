/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:25:33 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/20 18:15:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	reverse_rotate_one(t_stack **stack)
{
	t_stack	*last;
	t_stack	*before_last;

	before_last = *stack;
	last = (*stack)->next;
	while (last->next)
	{
		last = last->next;
		before_last = before_last->next;
	}
	last->next = *stack;
	*stack = last;
	before_last->next = NULL;
}

void	rra(t_stack **stack_a, t_bench *bench)
{
	if (!stack_a || !*stack_a || !(*stack_a)->next)
		return ;
	reverse_rotate_one(stack_a);
	write_operation(bench, OP_RRA, "rra\n", 4);
}

void	rrb(t_stack **stack_b, t_bench *bench)
{
	if (!stack_b || !*stack_b || !(*stack_b)->next)
		return ;
	reverse_rotate_one(stack_b);
	write_operation(bench, OP_RRB, "rrb\n", 4);
}

void	rrr(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	if (stack_a && *stack_a && (*stack_a)->next)
		reverse_rotate_one(stack_a);
	if (stack_b && *stack_b && (*stack_b)->next)
		reverse_rotate_one(stack_b);
	write_operation(bench, OP_RRR, "rrr\n", 4);
}

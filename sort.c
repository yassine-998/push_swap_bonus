/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:39:05 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/20 18:15:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_two(t_stack **stack_a, t_bench *bench)
{
	if ((*stack_a)->value > (*stack_a)->next->value)
		sa(stack_a, bench);
}

void	sort_three(t_stack **stack_a, t_bench *bench)
{
	int	a;
	int	b;
	int	c;

	a = (*stack_a)->value;
	b = (*stack_a)->next->value;
	c = (*stack_a)->next->next->value;
	if (a > b && b < c && a < c)
		sa(stack_a, bench);
	else if (a < b && b > c && a < c)
	{
		sa(stack_a, bench);
		ra(stack_a, bench);
	}
	else if (a > b && b > c)
	{
		sa(stack_a, bench);
		rra(stack_a, bench);
	}
	else if (a > b && b < c && a > c)
		ra(stack_a, bench);
	else if (a < b && b > c && a > c)
		rra(stack_a, bench);
}

void	sort_five(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	int	rank;

	indexing(*stack_a);
	rank = 0;
	while (stack_size(*stack_a) > 3)
	{
		bring_to_top(stack_a, rank, bench);
		pb(stack_a, stack_b, bench);
		rank++;
	}
	sort_three(stack_a, bench);
	while (*stack_b)
		pa(stack_a, stack_b, bench);
}

int	get_strategy(t_options *opt, t_bench *bench)
{
	if (opt->strategy != STRAT_ADAPTIVE)
		return (opt->strategy);
	if (bench->pairs == 0 || bench->mistakes * 5 < bench->pairs)
		return (STRAT_SIMPLE);
	if (bench->mistakes * 2 < bench->pairs)
		return (STRAT_MEDIUM);
	return (STRAT_COMPLEX);
}

void	run_sort(t_stack **a, t_stack **b, int strategy, t_bench *bench)
{
	int	size;

	size = stack_size(*a);
	if (size == 2)
		sort_two(a, bench);
	else if (size == 3)
		sort_three(a, bench);
	else if (size <= 5)
		sort_five(a, b, bench);
	else if (strategy == STRAT_SIMPLE)
		sort_simple(a, b, bench);
	else if (strategy == STRAT_MEDIUM)
		sort_medium(a, b, bench);
	else
		sort_complex(a, b, bench);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:48:13 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/20 18:15:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	max_bits(int rank)
{
	int	max_bit;

	max_bit = 0;
	while (rank > 0)
	{
		max_bit++;
		rank = rank >> 1;
	}
	return (max_bit);
}

static void	radix_pass(t_stack **stack_a, t_stack **stack_b, int bit,
		t_bench *bench)
{
	int	k;
	int	size;

	size = stack_size(*stack_a);
	k = 0;
	while (k < size)
	{
		if (((*stack_a)->rank >> bit) & 1)
			ra(stack_a, bench);
		else
			pb(stack_a, stack_b, bench);
		k++;
	}
	while (*stack_b)
		pa(stack_a, stack_b, bench);
}

static void	radix_sort(t_stack **stack_a, t_stack **stack_b, int max_bit,
		t_bench *bench)
{
	int	i;

	i = 0;
	while (i < max_bit)
	{
		radix_pass(stack_a, stack_b, i, bench);
		i++;
	}
}

void	sort_complex(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	int	max_bit;
	int	max_rank;

	indexing(*stack_a);
	max_rank = highest_rank(*stack_a);
	max_bit = max_bits(max_rank);
	radix_sort(stack_a, stack_b, max_bit, bench);
}

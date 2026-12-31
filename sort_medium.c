/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 05:17:04 by username          #+#    #+#             */
/*   Updated: 2026/12/31 15:37:27 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void sort_chunks(t_stack * *stack_a, t_stack * *stack_b,
	int	size_chunk, t_bench *bench)
{
	int	boundary;
	int	fake_size;
	int	j;

	boundary = size_chunk;
	while (*stack_a)
	{
		fake_size = stack_size(*stack_a);
		j = 0;
		while (j < fake_size)
		{
			if ((*stack_a)->rank < boundary)
				pb(stack_a, stack_b, bench);
			else
				ra(stack_a, bench);
			j++;
		}
		boundary += size_chunk;
	}
}

void	push_max_back(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	int	rank;

	rank = highest_rank(*stack_b);
	bring_b_to_top(stack_b, rank, bench);
	pa(stack_a, stack_b, bench);
}

void	sort_medium(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	int	size_chunk;

	indexing(*stack_a);
	size_chunk = get_chunk_size(stack_size(*stack_a));
	sort_chunks(stack_a, stack_b, size_chunk, bench);
	while (*stack_b)
		push_max_back(stack_a, stack_b, bench);
}

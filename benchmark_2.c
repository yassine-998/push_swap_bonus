/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   benchmark_2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:05:50 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/21 10:00:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	print_class(int used)
{
	if (used == STRAT_MEDIUM)
		bench_putstr("O(n" BENCH_SQRT "n)\n");
	else if (used == STRAT_COMPLEX)
		bench_putstr("O(n log n)\n");
	else
		bench_putstr("O(n^2)\n");
}

void	print_strategy(int requested, int used)
{
	bench_label("strategy");
	if (requested == STRAT_ADAPTIVE)
		bench_putstr("Adaptive / ");
	else if (requested == STRAT_SIMPLE)
		bench_putstr("Simple / ");
	else if (requested == STRAT_MEDIUM)
		bench_putstr("Medium / ");
	else
		bench_putstr("Complex / ");
	print_class(used);
}

void	print_counts(t_bench *b)
{
	bench_putstr("[bench] ");
	bench_count("sa", b->count[OP_SA], 0);
	bench_count("sb", b->count[OP_SB], 0);
	bench_count("ss", b->count[OP_SS], 0);
	bench_count("pa", b->count[OP_PA], 0);
	bench_count("pb", b->count[OP_PB], 1);
	bench_putstr("\n[bench] ");
	bench_count("ra", b->count[OP_RA], 0);
	bench_count("rb", b->count[OP_RB], 0);
	bench_count("rr", b->count[OP_RR], 0);
	bench_count("rra", b->count[OP_RRA], 0);
	bench_count("rrb", b->count[OP_RRB], 0);
	bench_count("rrr", b->count[OP_RRR], 1);
	bench_putstr("\n");
}

void	bench_add(t_bench *bench, int op)
{
	if (!bench || op < OP_SA || op > OP_RRR)
		return ;
	bench->count[op]++;
}

void	bench_disorder(t_stack *stack, t_bench *bench)
{
	t_stack	*tmp;
	t_stack	*next;

	tmp = stack;
	while (tmp)
	{
		next = tmp->next;
		while (next)
		{
			bench->pairs++;
			if (tmp->value > next->value)
				bench->mistakes++;
			next = next->next;
		}
		tmp = tmp->next;
	}
}

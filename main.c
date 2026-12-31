/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:07:16 by username          #+#    #+#             */
/*   Updated: 2026/12/30 14:01:58 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	parse_input(int ac, char **av, t_stack **a, t_options *opt)
{
	if (!parse_args(ac, av, a, opt))
	{
		clean_list(a);
		write(2, "Error\n", 6);
		return (0);
	}
	return (1);
}

static bool	is_sorted(t_stack *stack)
{
	t_stack	*current;

	if (!stack)
		return (true);
	current = stack;
	while (current->next)
	{
		if (current->value > current->next->value)
			return (false);
		current = current->next;
	}
	return (true);
}

int	main(int ac, char **av)
{
	t_stack		*a;
	t_stack		*b;
	t_options	opt;
	t_bench		bench;
	int			used;

	if (ac == 1)
		return (0);
	a = NULL;
	b = NULL;
	bench = (t_bench)
	{
		0
	};
	if (!parse_input(ac, av, &a, &opt))
		return (1);
	bench_disorder(a, &bench);
	used = get_strategy(&opt, &bench);
	if (!is_sorted(a))
		run_sort(&a, &b, used, &bench);
	if (opt.bench)
		bench_report(&bench, opt.strategy, used);
	clean_list(&a);
	clean_list(&b);
	return (0);
}

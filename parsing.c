/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:07:05 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/20 18:15:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	check_flags(int ac, char **av, int *start, t_options *opt)
{
	while (*start < ac && av[*start][0] == '-' && av[*start][1] == '-')
	{
		if (parse_flag(av[*start], opt) < 0)
			return (0);
		(*start)++;
	}
	return (1);
}

static int	build_stack(int ac, char **av, int start, t_stack **stack_a)
{
	int	len;
	int	*values;

	len = count_values(ac, av, start);
	if (len <= 0)
		return (0);
	values = malloc(sizeof(int) * len);
	if (!values)
		return (0);
	if (fill_values(ac, av, start, values) != len
		|| !check_duplicate(values, len))
		return (free(values), 0);
	*stack_a = stack_init(values, len);
	free(values);
	if (!*stack_a)
		return (0);
	return (1);
}

int	parse_args(int ac, char **av, t_stack **stack_a, t_options *opt)
{
	int	start;

	*stack_a = NULL;
	opt->strategy = STRAT_ADAPTIVE;
	opt->strategy_set = 0;
	opt->bench = 0;
	start = 1;
	if (!check_flags(ac, av, &start, opt))
		return (0);
	return (build_stack(ac, av, start, stack_a));
}

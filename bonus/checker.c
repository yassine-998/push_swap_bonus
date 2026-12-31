/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 13:18:49 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/30 13:19:01 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int ac, char **av)
{
	t_stack	*a;
	t_stack	*b;
	t_options	opt;
	int		status;

	a = NULL;
	b = NULL;
	if (ac == 1)
		return (0);
	if (!parse_args(ac, av, &a, &opt))
		return (write(2, "Error\n", 6), 1);
	status = checker_read(&a, &b);
	if (status < 0)
	{
		clean_list(&a);
		clean_list(&b);
		return (write(2, "Error\n", 6), 1);
	}
	if (checker_sorted(a) && !b)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	clean_list(&a);
	clean_list(&b);
	return (0);
}

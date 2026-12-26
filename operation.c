/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operation.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 18:15:00 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/21 10:00:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	write_operation(t_bench *bench, int op, char *str, int len)
{
	bench_add(bench, op);
	write(1, str, len);
}

void	bench_count(char *name, long value, int last)
{
	bench_putstr(name);
	bench_putstr(":  ");
	bench_putnbr(value);
	if (!last)
		bench_putstr("  ");
}

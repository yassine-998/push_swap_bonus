/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_mark.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:05:42 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/21 10:00:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	bench_putstr(char *str)
{
	if (!str)
		return ;
	write(2, str, ft_strlen(str));
}

void	bench_putnbr(long n)
{
	char	digits[20];
	int		i;

	if (n <= 0)
	{
		bench_putstr("0");
		return ;
	}
	i = 0;
	while (n > 0)
	{
		digits[i++] = (n % 10) + '0';
		n /= 10;
	}
	while (i > 0)
		write(2, &digits[--i], 1);
}

void	bench_putpercent(long mistakes, long pairs)
{
	long	value;

	value = 0;
	if (pairs > 0)
		value = (mistakes * 10000 + pairs / 2) / pairs;
	bench_putnbr(value / 100);
	bench_putstr(".");
	if (value % 100 < 10)
		bench_putstr("0");
	bench_putnbr(value % 100);
	bench_putstr("%\n");
}

void	bench_label(char *name)
{
	bench_putstr("[bench] ");
	bench_putstr(name);
	bench_putstr(":  ");
}

void	bench_report(t_bench *b, int requested, int used)
{
	long	total;
	int		i;

	total = 0;
	i = 0;
	while (i < OP_COUNT)
		total += b->count[i++];
	bench_label("disorder");
	bench_putpercent(b->mistakes, b->pairs);
	print_strategy(requested, used);
	bench_label("total_ops");
	bench_putnbr(total);
	bench_putstr("\n");
	print_counts(b);
}

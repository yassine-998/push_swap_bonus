/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_read.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 13:22:23 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/30 13:22:26 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_operation(char *line)
{
	if (!ft_strcmp(line, "sa"))
		return (OP_SA);
	if (!ft_strcmp(line, "sb"))
		return (OP_SB);
	if (!ft_strcmp(line, "ss"))
		return (OP_SS);
	if (!ft_strcmp(line, "pa"))
		return (OP_PA);
	if (!ft_strcmp(line, "pb"))
		return (OP_PB);
	if (!ft_strcmp(line, "ra"))
		return (OP_RA);
	if (!ft_strcmp(line, "rb"))
		return (OP_RB);
	if (!ft_strcmp(line, "rr"))
		return (OP_RR);
	if (!ft_strcmp(line, "rra"))
		return (OP_RRA);
	if (!ft_strcmp(line, "rrb"))
		return (OP_RRB);
	if (!ft_strcmp(line, "rrr"))
		return (OP_RRR);
	return (-1);
}

static int	read_line(char *line)
{
	char	c;
	int		len;
	int		ret;
	int		overflow;

	len = 0;
	overflow = 0;
	while (1)
	{
		ret = read(0, &c, 1);
		if (ret <= 0)
		{
			if (ret < 0 || len > 0 || overflow)
				return (-1);
			return (0);
		}
		if (c == '\n')
			break ;
		if (len < 3)
			line[len++] = c;
		else
			overflow = 1;
	}
	if (overflow || len == 0)
		return (-1);
	line[len] = '\0';
	return (1);
}

int	checker_read(t_stack **a, t_stack **b)
{
	char	line[4];
	int		status;
	int		op;

	while (1)
	{
		status = read_line(line);
		if (status == 0)
			return (1);
		if (status < 0)
			return (-1);
		op = get_operation(line);
		if (op < 0 || !checker_execute(op, a, b))
			return (-1);
	}
}

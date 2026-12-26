/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 05:16:00 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/20 18:15:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_split(char **s)
{
	int	i;

	if (!s)
		return ;
	i = 0;
	while (s[i])
		free(s[i++]);
	free(s);
}

int	parse_flag(char *arg, t_options *opt)
{
	if (!ft_strcmp(arg, "--bench") && !opt->bench)
		return (opt->bench = 1, 1);
	if (opt->strategy_set)
		return (-1);
	if (!ft_strcmp(arg, "--simple"))
		opt->strategy = STRAT_SIMPLE;
	else if (!ft_strcmp(arg, "--medium"))
		opt->strategy = STRAT_MEDIUM;
	else if (!ft_strcmp(arg, "--complex"))
		opt->strategy = STRAT_COMPLEX;
	else if (!ft_strcmp(arg, "--adaptive"))
		opt->strategy = STRAT_ADAPTIVE;
	else
		return (-1);
	opt->strategy_set = 1;
	return (1);
}

int	count_values(int ac, char **av, int start)
{
	char	**tab;
	int		i;
	int		j;
	int		count;

	i = start;
	count = 0;
	while (i < ac)
	{
		tab = ft_split(av[i++], ' ');
		if (!tab)
			return (-1);
		j = 0;
		while (tab[j])
		{
			if (!is_number(tab[j]) || !range_check(tab[j]))
				return (free_split(tab), -1);
			count++;
			j++;
		}
		free_split(tab);
	}
	return (count);
}

int	fill_values(int ac, char **av, int start, int *values)
{
	char	**tab;
	int		i;
	int		j;
	int		k;

	i = start;
	k = 0;
	while (i < ac)
	{
		tab = ft_split(av[i++], ' ');
		if (!tab)
			return (-1);
		if (!tab[0])
			return (free_split(tab), -1);
		j = 0;
		while (tab[j])
			values[k++] = ft_atoi(tab[j++]);
		free_split(tab);
	}
	return (k);
}

int	check_duplicate(int *arry, int len)
{
	int	i;
	int	j;

	i = 0;
	while (i < len)
	{
		j = i + 1;
		while (j < len)
		{
			if (arry[i] == arry[j])
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_range.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 10:01:46 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/20 18:15:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return (s1[i] - s2[i]);
}

static char	*copy_rest(char *str, char *p, int i, int k)
{
	while (str[i])
		p[k++] = str[i++];
	p[k] = '\0';
	return (p);
}

static char	*skip_zero(char *str)
{
	char	*p;
	int		i;
	int		k;

	p = malloc(sizeof(char) * (ft_strlen(str) + 1));
	if (!p)
		return (NULL);
	i = 0;
	k = 0;
	if (str[i] == '-')
		p[k++] = str[i++];
	else if (str[i] == '+')
		i++;
	while (str[i] == '0')
		i++;
	if (!str[i])
	{
		p[k++] = '0';
		p[k] = '\0';
		return (p);
	}
	return (copy_rest(str, p, i, k));
}

static int	check_range_str(char *tmp)
{
	char	*limit;
	int		offset;

	offset = 0;
	limit = INT_MAX_STR;
	if (tmp[0] == '-')
	{
		offset = 1;
		limit = &INT_MIN_STR[1];
	}
	if (ft_strlen(tmp + offset) < ft_strlen(limit))
		return (1);
	if (ft_strlen(tmp + offset) == ft_strlen(limit)
		&& ft_strcmp(tmp + offset, limit) <= 0)
		return (1);
	return (0);
}

int	range_check(char *str)
{
	char	*tmp;
	int		result;

	tmp = skip_zero(str);
	if (!tmp)
		return (0);
	result = check_range_str(tmp);
	free(tmp);
	return (result);
}

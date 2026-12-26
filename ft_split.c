/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaelaaja <yaelaaja@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 10:50:22 by yaelaaja          #+#    #+#             */
/*   Updated: 2026/12/20 18:15:00 by yaelaaja         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_words(char const *s, char c)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		while (s[i] && s[i] == c)
			i++;
		if (s[i] && s[i] != c)
			count++;
		while (s[i] && s[i] != c)
			i++;
	}
	return (count);
}

static char	**free_words(char **words, int i)
{
	while (i > 0)
		free(words[--i]);
	free(words);
	return (NULL);
}

static char	**alloc_words(char const *s, char c)
{
	char	**words;

	words = malloc(sizeof(char *) * (count_words(s, c) + 1));
	if (!words)
		return (NULL);
	return (words);
}

static char	**fill_words(char const *s, char c, char **words)
{
	int	i;
	int	j;
	int	start;
	int	nb_words;

	i = 0;
	start = 0;
	nb_words = count_words(s, c);
	while (i < nb_words)
	{
		while (s[start] == c)
			start++;
		j = start;
		while (s[j] && s[j] != c)
			j++;
		words[i] = ft_substr(s, start, j - start);
		if (!words[i])
			return (free_words(words, i));
		i++;
		start = j;
	}
	words[i] = NULL;
	return (words);
}

char	**ft_split(char const *s, char c)
{
	char	**words;

	if (!s)
		return (NULL);
	words = alloc_words(s, c);
	if (!words)
		return (NULL);
	return (fill_words(s, c, words));
}

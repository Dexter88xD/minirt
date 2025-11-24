/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_gc_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 18:03:26 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/24 23:16:53 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

static int	count_words(char *s, char c)
{
	int	word;
	int	i;

	word = 0;
	i = 0;
	if (!s[i])
		return (0);
	while (s[i] == c)
		i++;
	while (s[i])
	{
		if (s[i] != c && (s[i + 1] == c || s[i + 1] == '\0'))
			word++;
		i++;
	}
	return (word);
}

static char	*ft_allocate(char const *s, int start, size_t len, t_scene *scene)
{
	char	*sub_sub;
	int		i;

	i = 0;
	sub_sub = (char *)ft_malloc(scene->gc, (len + 1) * sizeof(char));
	if (sub_sub == NULL)
		return (NULL);
	while (len > 0 && s[start])
	{
		sub_sub[i++] = s[start++];
		len--;
	}
	sub_sub[i] = '\0';
	return (sub_sub);
}

static void	free_all(char **s, int j)
{
	while (j > 0)
		free(s[j--]);
	free(s);
}

static char	**ft_fill(t_scene *scene, char *s, char c, int word)
{
	t_num	num;
	int		start_pos;
	char	**result;

	num.i = 0;
	num.j = 0;
	result = (char **)ft_malloc(scene->gc, (word + 1) * sizeof(char *));
	if (!result)
		return (NULL);
	while (num.j < word)
	{
		while (s[num.i] == c && s[num.i])
			num.i++;
		start_pos = num.i;
		while (s[num.i] != c && s[num.i])
			num.i++;
		result[num.j] = ft_allocate(s, start_pos, num.i - start_pos, scene);
		if (!result[num.j])
			return (free_all(result, num.j), NULL);
		num.j++;
	}
	result[num.j] = NULL;
	return (result);
}

char	**ft_split_gc(t_scene *scene, char const *s, char c)
{
	int		word;
	char	**result;

	if (!s)
		return (0);
	word = count_words((char *)s, c);
	result = ft_fill(scene, (char *)s, c, word);
	return (result);
}

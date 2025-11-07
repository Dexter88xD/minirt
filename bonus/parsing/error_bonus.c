/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 15:09:34 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/07 17:04:49 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minirt_bonus.h"

void	ft_free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
		free(split[i++]);
	free(split);
}

int	is_valid_num(char *str)
{
	int	i;
	int	has_dig;
	int	has_dot;

	i = 0;
	has_dig = 0;
	has_dot = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	while (str[i])
	{
		if (str[i] == '.')
		{
			if (has_dot)
				return (0);
			has_dot = 1;
			i++;
			continue ;
		}
		if (!ft_isdigit(str[i]))
			return (0);
		has_dig = 1;
		i++;
	}
	return (has_dig);
}

void	ft_error(t_scene *sc, char *msg)
{
	ft_printf("%s\n", msg);
	if (sc && sc->gc)
		ft_free_all(sc->gc);
	exit(1);
}

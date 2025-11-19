/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 17:16:01 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/19 19:02:40 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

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

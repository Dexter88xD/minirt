/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 15:09:34 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/25 14:42:11 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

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

void	check_range(t_vec3 vec, t_scene *scene)
{
	if (vec.x < -1 || vec.x > 1 || vec.y < -1 || vec.y > 1 || vec.z < -1
		|| vec.z > 1)
		ft_error(scene, "Error: Invalid vector range!");
	if (fabs(vec.x) < 1e-6 && fabs(vec.y) < 1e-6 && fabs(vec.z) < 1e-6)
		ft_error(scene, "Error: Vector cannot be (0,0,0)!");
}

int	ft_num_tokens(char **token)
{
	int	i;

	i = 0;
	if (!token)
		return (0);
	while (token[i])
		i++;
	return (i);
}

void	validate_color(char **s, t_color *color, t_scene *scene)
{
	if (!s || ft_num_tokens(s) != 3)
		ft_error(scene, "Error: Invalid color format!");
	if (!is_valid_num(s[0]) || !is_valid_num(s[1]) || !is_valid_num(s[2]))
		ft_error(scene, "Error: Invalid number in color!");
	color->r = ft_atof(s[0]);
	color->g = ft_atof(s[1]);
	color->b = ft_atof(s[2]);
	if (!(color->r >= 0 && color->r <= 255 && color->g >= 0 && color->g <= 255
			&& color->b >= 0 && color->b <= 255))
		ft_error(scene, "Error: Color value out of range!");
}

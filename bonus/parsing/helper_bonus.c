/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 15:10:35 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/09 18:41:52 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minirt_bonus.h"

int	check_rt(char *str)
{
	char	*extension;

	extension = ft_strrchr(str, '.');
	if (!extension)
		return (0);
	if (extension == str)
		return (0);
	else if (*(extension - 1) == '/')
		return (0);
	else if (!ft_strcmp(extension, ".rt"))
		return (1);
	return (0);
}

void	process_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] == '\t')
			line[i] = ' ';
		i++;
	}
	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	line[i] = '\0';
}

void	handle_id(char **tokens, t_scene *scene)
{
	if (ft_strcmp(tokens[0], "A") == 0)
		parse_ambient(tokens, scene);
	else if (ft_strcmp(tokens[0], "C") == 0)
		parse_camera(tokens, scene);
	else if (ft_strcmp(tokens[0], "L") == 0)
		parse_light(tokens, scene);
	else if (ft_strcmp(tokens[0], "sp") == 0)
		parse_sphere(tokens, scene);
	else if (ft_strcmp(tokens[0], "pl") == 0)
		parse_plane(tokens, scene);
	else if (ft_strcmp(tokens[0], "cy") == 0)
		parse_cylinder(tokens, scene);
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
	{
		ft_free_split(s);
		ft_error(scene, "Error: Invalid color format!");
	}
	if (!is_valid_num(s[0]) || !is_valid_num(s[1]) || !is_valid_num(s[2]))
	{
		ft_free_split(s);
		ft_error(scene, "Error: Invalid number in color!");
	}
	color->r = ft_atof(s[0]);
	color->g = ft_atof(s[1]);
	color->b = ft_atof(s[2]);
	if (!(color->r >= 0 && color->r <= 255 && color->g >= 0 && color->g <= 255
			&& color->b >= 0 && color->b <= 255))
	{
		ft_free_split(s);
		ft_error(scene, "Error: Color value out of range!");
	}
}

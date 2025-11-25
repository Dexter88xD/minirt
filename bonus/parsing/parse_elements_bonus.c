/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_elements.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 15:11:38 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/25 14:10:45 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

void	parse_ambient(char **tokens, t_scene *scene)
{
	if (scene->ambient.ratio != 0)
		ft_error(scene, "Error: Duplicate ambient!");
	if (ft_num_tokens(tokens) != 3)
		ft_error(scene, "Error: Invalid syntax");
	if (!is_valid_num(tokens[1]))
		ft_error(scene, "Error: Invalid ambient ratio!");
	scene->ambient.ratio = ft_atof(tokens[1]);
	if (scene->ambient.ratio < 0.0 || scene->ambient.ratio > 1.0)
		ft_error(scene, "Error: Invalid ambient ratio!");
	scene->ambient.color = parse_color(tokens[2], scene);
}

void	parse_camera(char **tokens, t_scene *scene)
{
	if (scene->camera.fov != 0)
		ft_error(scene, "Error: Duplicate camera!");
	if (ft_num_tokens(tokens) != 4)
		ft_error(scene, "Error: Invalid syntax!");
	scene->camera.pos = parse_vec3(tokens[1], scene);
	scene->camera.dir = parse_vec3(tokens[2], scene);
	check_range(scene->camera.dir, scene);
	scene->camera.dir = vec_norm(scene->camera.dir);
	if (!is_valid_num(tokens[3]))
		ft_error(scene, "Error: Invalid FOV!");
	scene->camera.fov = ft_atof(tokens[3]);
	if (scene->camera.fov < 0 || scene->camera.fov > 180)
		ft_error(scene, "Error: Invalid FOV range!");
}

void	parse_light(char **tokens, t_scene *scene)
{
	t_light	*light;
	t_light	*curr;

	if (ft_num_tokens(tokens) != 4)
		ft_error(scene, "Error: Invalid syntax!");
	light = ft_malloc(scene->gc, sizeof(t_light));
	if (!light)
		ft_error(scene, "Error: Malloc failed!");
	light->pos = parse_vec3(tokens[1], scene);
	if (!is_valid_num(tokens[2]))
		ft_error(scene, "Error: Invalid brightness!");
	light->ratio = ft_atof(tokens[2]);
	if (light->ratio < 0.0 || light->ratio > 1.0)
		ft_error(scene, "Error: Light brightness out of range!");
	light->color = parse_color(tokens[3], scene);
	light->next = NULL;
	if (!scene->lights)
		scene->lights = light;
	else
	{
		curr = scene->lights;
		while (curr->next)
			curr = curr->next;
		curr->next = light;
	}
}

t_color	parse_color(char *str, t_scene *scene)
{
	char	**s;
	t_color	color;

	s = ft_split_gc(scene, str, ',');
	validate_color(s, &color, scene);
	color.r = color.r / 255.0;
	color.g = color.g / 255.0;
	color.b = color.b / 255.0;
	return (color);
}

t_vec3	parse_vec3(char *str, t_scene *scene)
{
	char	**s;
	t_vec3	vec;

	s = ft_split_gc(scene, str, ',');
	if (!s || ft_num_tokens(s) != 3)
		ft_error(scene, "Error: Invalid vector format!");
	if (!is_valid_num(s[0]) || !is_valid_num(s[1]) || !is_valid_num(s[2]))
		ft_error(scene, "Error: Invalid number in vector!");
	vec.x = ft_atof(s[0]);
	vec.y = ft_atof(s[1]);
	vec.z = ft_atof(s[2]);
	return (vec);
}

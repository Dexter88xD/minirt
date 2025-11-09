/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_light_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 19:26:13 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/09 19:39:59 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minirt_bonus.h"

void	parse_camera(char **tokens, t_scene *scene)
{
	if (scene->camera.fov != 0)
		ft_error(scene, "Error: Duplicate camera!");
	if (ft_num_tokens(tokens) != 4)
		ft_error(scene, "Error: Invalid syntax!");
	scene->camera.pos = parse_vec3(tokens[1], scene);
	scene->camera.dir = parse_vec3(tokens[2], scene);
	if (!is_valid_num(tokens[3]))
		ft_error(scene, "Error: Invalid FOV!");
	scene->camera.fov = ft_atof(tokens[3]);
	if (scene->camera.fov < 0 || scene->camera.fov > 180)
		ft_error(scene, "Error: Invalid FOV range!");
	scene->camera.dir = vec_norm(scene->camera.dir);
}

void	add_light(t_scene *scene, t_light *light)
{
	t_light	*curr;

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

void	parse_light(char **tokens, t_scene *scene)
{
	t_light	*light;

	if (ft_num_tokens(tokens) < 3 || ft_num_tokens(tokens) > 4)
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
	if (tokens[3])
		light->color = parse_color(tokens[3], scene);
	else
	{
		light->color.r = 1;
		light->color.g = 1;
		light->color.b = 1;
	}
	light->next = NULL;
	add_light(scene, light);
}

bool	parse_specular(char *k_s_token, char *shininess_token, double *k_s,
		double *shininess)
{
	*k_s = 0.0;
	*shininess = 0.0;
	if ((k_s_token && !shininess_token) || (!k_s_token && shininess_token))
		return (false);
	if (k_s_token)
	{
		if (!is_valid_num(k_s_token))
			return (false);
		*k_s = ft_atof(k_s_token);
		if (*k_s < 0.0 || *k_s > 1.0)
			return (false);
	}
	if (shininess_token)
	{
		if (!is_valid_num(shininess_token))
			return (false);
		*shininess = ft_atof(shininess_token);
		if (*shininess < 1.0 || *shininess > 256.0)
			return (false);
	}
	return (true);
}

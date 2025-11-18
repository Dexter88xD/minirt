/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_light_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 19:26:13 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/18 10:44:19 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

//Function to check the validity of the normalised vactor if it's in [-1, 1]
bool	check_range(t_vec3 vec)
{
	if (vec.x < -1 || vec.x > 1 || vec.y < -1 || vec.y > 1 || vec.z < -1 || vec.z > 1)
		return (false);
	return (true);
}

void	parse_camera(char **tokens, t_scene *scene)
{
	if (scene->camera.fov != 0)
		ft_error(scene, "Error: Duplicate camera!");
	if (ft_num_tokens(tokens) != 4)
		ft_error(scene, "Error: Invalid syntax!");
	scene->camera.pos = parse_vec3(tokens[1], scene);
	// scene->camera.dir = parse_vec3(tokens[2], scene);
	//<changes made>
	scene->camera.dir = parse_vec3(tokens[2], scene);
	if (!check_range(scene->camera.dir))
		ft_error(scene, "Error: Invalid vector range!");
	//<end of changes made>
	if (!is_valid_num(tokens[3]))
		ft_error(scene, "Error: Invalid FOV!");
	scene->camera.fov = ft_atof(tokens[3]);
	if (scene->camera.fov < 0 || scene->camera.fov > 180)
		ft_error(scene, "Error: Invalid FOV range!");
	//<No need to normalise the input because the input is already normalised>	
	// scene->camera.dir = vec_norm(scene->camera.dir);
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

	//should be exactly 4 arguments	because this is the bonus
	// if (ft_num_tokens(tokens) < 3 || ft_num_tokens(tokens) > 4)
	if (ft_num_tokens(tokens) != 4) // I replaced it with this one!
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
	// if (tokens[3])
	// 	light->color = parse_color(tokens[3], scene);
	// else
	// {
	// 	light->color.r = 1;
	// 	light->color.g = 1;
	// 	light->color.b = 1;
	// }
	light->next = NULL;
	add_light(scene, light);
}

bool	parse_specular(char *k_s_token, char *n_token, double *k_s, double *n)
{
	*k_s = 0.0;
	*n = 0.0;
	if ((k_s_token && !n_token) || (!k_s_token && n_token))
		return (false);
	if (k_s_token)
	{
		if (!is_valid_num(k_s_token))
			return (false);
		*k_s = ft_atof(k_s_token);
		if (*k_s < 0.0 || *k_s > 1.0)
			return (false);
	}
	if (n_token)
	{
		if (!is_valid_num(n_token))
			return (false);
		*n = ft_atof(n_token);
		if (*n < 1.0 || *n > 256.0)
			return (false);
	}
	return (true);
}

t_plane	*init_plane(char **tokens, t_scene *scene)
{
	t_plane	*plane;

	plane = ft_malloc(scene->gc, sizeof(t_plane));
	if (!plane)
		ft_error(scene, "Error: Malloc failed!");
	plane->color = parse_color(tokens[3], scene);
	//<changes made>
	plane->normal = parse_vec3(tokens[2], scene);
	if (!check_range(plane->normal))
		ft_error(scene, "Error: Invalid vector range!");
	// plane->normal = vec_norm(parse_vec3(tokens[2], scene));
	//<end of changes made>
	plane->point = parse_vec3(tokens[1], scene);
	if (ft_num_tokens(tokens) == 6)
	{
		if (!parse_specular(tokens[4], tokens[5], &plane->k_s,
				&plane->shininess))
			ft_error(scene, "Error: Invalid specular parameters!");
	}
	else
	{
		plane->k_s = 0;
		plane->shininess = 0;
	}
	return (plane);
}

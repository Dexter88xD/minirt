/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_objects_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 19:26:13 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/25 14:46:07 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

void	parse_sphere(char **tokens, t_scene *scene)
{
	t_sphere	*sphere;
	t_object	*object;

	if (ft_num_tokens(tokens) != 4 && ft_num_tokens(tokens) != 6)
		ft_error(scene, "Error: Invalid syntax!");
	sphere = init_sphere(tokens, scene);
	object = ft_malloc(scene->gc, sizeof(t_object));
	if (!object)
		ft_error(scene, "Error: Malloc failed!");
	object->type = SPHERE;
	object->data = sphere;
	object->next = scene->objects;
	scene->objects = object;
}

void	parse_plane(char **tokens, t_scene *scene)
{
	t_plane		*plane;
	t_object	*object;

	if (ft_num_tokens(tokens) != 4 && ft_num_tokens(tokens) != 6)
		ft_error(scene, "Error: Invalid syntax!");
	plane = init_plane(tokens, scene);
	object = ft_malloc(scene->gc, sizeof(t_object));
	if (!object)
		ft_error(scene, "Error: Malloc failed!");
	object->type = PLANE;
	object->data = plane;
	object->next = scene->objects;
	scene->objects = object;
}

void	parse_cylinder(char **tokens, t_scene *scene)
{
	t_cylinder	*cy;
	t_object	*obj;

	if (ft_num_tokens(tokens) != 6 && ft_num_tokens(tokens) != 8)
		ft_error(scene, "Error: Invalid syntax!");
	cy = init_cylinder(tokens, scene);
	if (ft_num_tokens(tokens) > 6)
	{
		if (!parse_specular(tokens[6], tokens[7], &cy->k_s, &cy->shininess))
			ft_error(scene, "Error: Invalid specular parameters!");
	}
	else
	{
		cy->k_s = 0;
		cy->shininess = 0;
	}
	obj = ft_malloc(scene->gc, sizeof(t_object));
	if (!obj)
		ft_error(scene, "Error: Malloc failed!");
	obj->type = CYLINDER;
	obj->data = cy;
	obj->next = scene->objects;
	scene->objects = obj;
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

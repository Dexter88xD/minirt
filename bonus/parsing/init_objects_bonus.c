/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_objects_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 15:10:35 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/25 14:47:00 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

t_sphere	*init_sphere(char **tokens, t_scene *scene)
{
	t_sphere	*sphere;

	sphere = ft_malloc(scene->gc, sizeof(t_sphere));
	if (!sphere)
		ft_error(scene, "Error: Malloc failed!");
	sphere->center = parse_vec3(tokens[1], scene);
	if (!is_valid_num(tokens[2]))
		ft_error(scene, "Error: Invalid sphere diameter!");
	sphere->radius = ft_atof(tokens[2]) / 2;
	if (sphere->radius <= 0)
		ft_error(scene, "Error: Sphere diameter must be positive!");
	sphere->color = parse_color(tokens[3], scene);
	if (ft_num_tokens(tokens) == 6)
	{
		if (!parse_specular(tokens[4], tokens[5], &sphere->k_s,
				&sphere->shininess))
			ft_error(scene, "Error: Invalid specular parameters!");
	}
	else
	{
		sphere->k_s = 0;
		sphere->shininess = 0;
	}
	return (sphere);
}

t_plane	*init_plane(char **tokens, t_scene *scene)
{
	t_plane	*plane;

	plane = ft_malloc(scene->gc, sizeof(t_plane));
	if (!plane)
		ft_error(scene, "Error: Malloc failed!");
	plane->color = parse_color(tokens[3], scene);
	plane->normal = parse_vec3(tokens[2], scene);
	check_range(plane->normal, scene);
	plane->normal = vec_norm(plane->normal);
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

t_cylinder	*init_cylinder(char **tokens, t_scene *scene)
{
	t_cylinder	*cy;

	cy = ft_malloc(scene->gc, sizeof(t_cylinder));
	if (!cy)
		ft_error(scene, "Error: Malloc failed!");
	cy->pos = parse_vec3(tokens[1], scene);
	cy->axis = parse_vec3(tokens[2], scene);
	check_range(cy->axis, scene);
	cy->axis = vec_norm(cy->axis);
	if (!is_valid_num(tokens[3]) || !is_valid_num(tokens[4]))
		ft_error(scene, "Error: Invalid cylinder dimensions!");
	cy->radius = ft_atof(tokens[3]) / 2.0;
	cy->height = ft_atof(tokens[4]);
	if (cy->radius <= 0 || cy->height <= 0)
		ft_error(scene, "Error: Cylinder dimensions must be positive!");
	cy->color = parse_color(tokens[5], scene);
	return (cy);
}

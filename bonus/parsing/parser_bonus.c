/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:39 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/10 09:13:17 by sohamdan         ###   ########.fr       */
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
		//added this section to avoid unconditional jump
		sphere->k_s = 0;
		sphere->shininess = 0;
	}
	return (sphere);
}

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
	plane = ft_malloc(scene->gc, sizeof(t_plane));
	if (!plane)
		ft_error(scene, "Error: Malloc failed!");
	plane->color = parse_color(tokens[3], scene);
	plane->normal = vec_norm(parse_vec3(tokens[2], scene));
	plane->point = parse_vec3(tokens[1], scene);
	if (ft_num_tokens(tokens) == 6)
	{
		if (!parse_specular(tokens[4], tokens[5], &plane->k_s,
				&plane->shininess))
			ft_error(scene, "Error: Invalid specular parameters!");
	}
	else
	{
		//added this section to avoid unconditional jump
		plane->k_s = 0;
		plane->shininess = 0;
	}
	object = ft_malloc(scene->gc, sizeof(t_object));
	if (!object)
		ft_error(scene, "Error: Malloc failed!");
	object->type = PLANE;
	object->data = plane;
	object->next = scene->objects;
	scene->objects = object;
}

t_cylinder	*init_cylinder(char **tokens, t_scene *scene)
{
	t_cylinder	*cy;

	cy = ft_malloc(scene->gc, sizeof(t_cylinder));
	if (!cy)
		ft_error(scene, "Error: Malloc failed!");
	cy->pos = parse_vec3(tokens[1], scene);
	cy->axis = vec_norm(parse_vec3(tokens[2], scene));
	if (!is_valid_num(tokens[3]) || !is_valid_num(tokens[4]))
		ft_error(scene, "Error: Invalid cylinder dimensions!");
	cy->radius = ft_atof(tokens[3]) / 2.0;
	cy->height = ft_atof(tokens[4]);
	if (cy->radius <= 0 || cy->height <= 0)
		ft_error(scene, "Error: Cylinder dimensions must be positive!");
	cy->color = parse_color(tokens[5], scene);
	if (ft_num_tokens(tokens) > 6)
	{
		if (!parse_specular(tokens[6], tokens[7], &cy->k_s, &cy->shininess))
			ft_error(scene, "Error: Invalid specular parameters!");
	}
	else
	{
		//added this section to avoid unconditional jump
		cy->k_s = 0;
		cy->shininess = 0;
	}
	return (cy);
}

void	parse_cylinder(char **tokens, t_scene *scene)
{
	t_cylinder	*cy;
	t_object	*obj;

	if (ft_num_tokens(tokens) != 6 && ft_num_tokens(tokens) != 8)
		ft_error(scene, "Error: Invalid syntax!");
	cy = init_cylinder(tokens, scene);
	obj = ft_malloc(scene->gc, sizeof(t_object));
	if (!obj)
		ft_error(scene, "Error: Malloc failed!");
	obj->type = CYLINDER;
	obj->data = cy;
	obj->next = scene->objects;
	scene->objects = obj;
}

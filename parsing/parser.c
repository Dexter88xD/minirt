/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:39 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/17 16:45:26 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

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

void	parse_light(char **tokens, t_scene *scene)
{
	t_light	light;

	if (scene->lights.ratio != 0)
		ft_error(scene, "Error: Duplicate light!");
	if (ft_num_tokens(tokens) < 3 || ft_num_tokens(tokens) > 4)
		ft_error(scene, "Error: Invalid syntax!");
	light.pos = parse_vec3(tokens[1], scene);
	if (!is_valid_num(tokens[2]))
		ft_error(scene, "Error: Invalid brightness!");
	light.ratio = ft_atof(tokens[2]);
	if (light.ratio < 0.0 || light.ratio > 1.0)
		ft_error(scene, "Error: Light brightness out of range!");
	if (tokens[3])
		light.color = parse_color(tokens[3], scene);
	else
	{
		light.color.r = 1;
		light.color.g = 1;
		light.color.b = 1;
	}
	scene->lights = light;
}

void	parse_sphere(char **tokens, t_scene *scene)
{
	t_sphere	*sphere;
	t_object	*object;

	if (ft_num_tokens(tokens) != 4)
		ft_error(scene, "Error: Invalid syntax!");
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

	if (ft_num_tokens(tokens) != 4)
		ft_error(scene, "Error: Invalid syntax!");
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

	if (ft_num_tokens(tokens) != 6)
		ft_error(scene, "Error: Invalid syntax!");
	cy = ft_malloc(scene->gc, sizeof(t_cylinder));
	if (!cy)
		ft_error(scene, "Error: Malloc failed!");
	cy->pos = parse_vec3(tokens[1], scene);
	//<changes made>
	cy->axis = parse_vec3(tokens[2], scene);
	if (!check_range(cy->axis))
		ft_error(scene, "Error: Invalid vector range!");
	// cy->axis = vec_norm(parse_vec3(tokens[2], scene));
	//<end of changes made>
	if (!is_valid_num(tokens[3]) || !is_valid_num(tokens[4]))
		ft_error(scene, "Error: Invalid cylinder dimensions!");
	cy->radius = ft_atof(tokens[3]) / 2.0;
	cy->height = ft_atof(tokens[4]);
	if (cy->radius <= 0 || cy->height <= 0)
		ft_error(scene, "Error: Cylinder dimensions must be positive!");
	cy->color = parse_color(tokens[5], scene);
	obj = ft_malloc(scene->gc, sizeof(t_object));
	if (!obj)
		ft_error(scene, "Error: Malloc failed!");
	obj->type = CYLINDER;
	obj->data = cy;
	obj->next = scene->objects;
	scene->objects = obj;
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:39 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/07 17:21:13 by mbouyi           ###   ########.fr       */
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

void	parse_light(char **tokens, t_scene *scene)
{
	t_light	*light;
	t_light *curr;

	if (ft_num_tokens(tokens) < 3 || ft_num_tokens(tokens) > 4)
		ft_error(scene, "Error: Invalid syntax!");
	light = ft_malloc(scene->gc,sizeof(t_light));
	if(!light)
		ft_error(scene,"Error: Malloc failed!");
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
	if(!scene->lights)
		scene->lights = light;
	else
	{
		curr = scene->lights;
		while (curr->next)
			curr = curr->next;
		curr->next = light;
	}
}
void parse_specular(char **tokens,int i,double *k_s,double *shininess,t_scene *scene)
{
	*k_s = 0.0;
	*shininess = 0.0;
	if(tokens[i])
	{
		if(!is_valid_num(tokens[i]))
			ft_error(scene,"Error: Invalid specular strength!");
		*k_s = ft_atof(tokens[i]);
		if(*k_s < 0.0 || *k_s > 1.0)
			ft_error(scene,"Error: Specular strength out of range!");
	}
	if(tokens[i + 1])
	{
		if(!is_valid_num(tokens[i + 1]))
			ft_error(scene,"Error: Invalid shininess!");
		*shininess = ft_atof(tokens[i + 1]);
		if(*shininess < 1.0 || *shininess > 256.0)
			ft_error(scene, "Error: Shininess out of range!");
	}
}

void	parse_sphere(char **tokens, t_scene *scene)
{
	t_sphere	*sphere;
	t_object	*object;

	if (ft_num_tokens(tokens) < 4 || ft_num_tokens(tokens) > 6)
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
	parse_specular(tokens,4,&sphere->k_s, &sphere->shininess,scene);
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

	if (ft_num_tokens(tokens) < 4 || ft_num_tokens(tokens) > 6)
		ft_error(scene, "Error: Invalid syntax!");
	plane = ft_malloc(scene->gc, sizeof(t_plane));
	if (!plane)
		ft_error(scene, "Error: Malloc failed!");
	plane->color = parse_color(tokens[3], scene);
	plane->normal = vec_norm(parse_vec3(tokens[2], scene));
	plane->point = parse_vec3(tokens[1], scene);
	parse_specular(tokens,4,&plane->k_s, &plane->shininess,scene);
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

	if (ft_num_tokens(tokens) < 6 || ft_num_tokens(tokens) > 8)
		ft_error(scene, "Error: Invalid syntax!");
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
	parse_specular(tokens,6,&cy->k_s, &cy->shininess,scene);
	obj = ft_malloc(scene->gc, sizeof(t_object));
	if (!obj)
		ft_error(scene, "Error: Malloc failed!");
	obj->type = CYLINDER;
	obj->data = cy;
	obj->next = scene->objects;
	scene->objects = obj;
}

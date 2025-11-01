/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:39 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/01 11:29:00 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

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

int	parse_scene(char *file, t_scene *scene)
{
	int		fd;
	char	*line;
	int		i;

	gc_init();
	if (!(check_rt(file)))
	{
		ft_printf("Error: Invalid file\n");
		return (1);
	}
	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (1);
	while ((line = get_next_line(fd)))
	{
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
		if (line[0] != '\0')
			parse_line(line, scene);
		free(line);
	}
	close(fd);
	return (0);
}

void	parse_line(char *line, t_scene *scene)
{
	char	**tokens;

	tokens = ft_split(line, ' ');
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
	else
		ft_printf("Error ahbebe\n");
	// free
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

t_color	parse_color(char *str)
{
	char	**s;
	t_color	color;

	s = ft_split(str, ',');
	if (!s || ft_num_tokens(s) != 3)
	{
		ft_printf("Invalid color format!");
		ft_free_all();
		exit(1);
	}
	color.r = ft_atof(s[0]);
	color.g = ft_atof(s[1]);
	color.b = ft_atof(s[2]);
	if (!(color.r >= 0 && color.r <= 255 && color.g >= 0 && color.g <= 255
			&& color.b >= 0 && color.b <= 255))
	{
		ft_printf("Color value out of range!");
		ft_free_all();
		exit(1);
	}
	color.r = color.r / 255.0;
	color.g = color.g / 255.0;
	color.b = color.b / 255.0;
	// freezplit
	return (color);
}

void	parse_ambient(char **tokens, t_scene *scene)
{
	if (scene->ambient.ratio != 0)
	{
		ft_printf("Duplicate ambient!");
		ft_free_all();
		exit(1);
	}
	if (ft_num_tokens(tokens) != 3)
	{
		ft_printf("Invalid syntax");
		ft_free_all();
		exit(1);
	}
	scene->ambient.ratio = ft_atof(tokens[1]);
	if (scene->ambient.ratio < 0.0 || scene->ambient.ratio > 1.0)
	{
		ft_printf("Ambient ratio out of range!");
		ft_free_all();
		exit(1);
	}
	scene->ambient.color = parse_color(tokens[2]);
}

t_vec3	parse_vec3(char *str)
{
	char	**s;
	t_vec3	vec;

	s = ft_split(str, ',');
	if (!s || ft_num_tokens(s) != 3)
	{
		ft_printf("Invalid vector format!");
		ft_free_all();
		exit(1);
	}
	vec.x = ft_atof(s[0]);
	vec.y = ft_atof(s[1]);
	vec.z = ft_atof(s[2]);
	// freezplit
	return (vec);
}

void	parse_camera(char **tokens, t_scene *scene)
{
	if (ft_num_tokens(tokens) != 4)
	{
		ft_printf("Invalid synatx!");
		ft_free_all();
		exit(1);
	}
	scene->camera.pos = parse_vec3(tokens[1]);
	scene->camera.dir = parse_vec3(tokens[2]);
	scene->camera.fov = ft_atof(tokens[3]);
	if (scene->camera.fov < 0 || scene->camera.fov > 180)
	{
		ft_printf("Invalid FOV");
		ft_free_all();
		exit(1);
	}
}

void	parse_light(char **tokens, t_scene *scene)
{
	t_light	*light;

	// I think this one should be: if (ft_num_tokens(tokens) < 3 || ft_num_tokens(tokens) > 4)
	if (ft_num_tokens(tokens) < 3 || ft_num_tokens(tokens) < 4)
	{
		ft_printf("Invalid syntax!");
		ft_free_all();
		exit(1);
	}
	light = ft_malloc(sizeof(t_light));
	if (!light)
	{
		ft_printf("ft_malloc ahbabe!");
		ft_free_all();
		exit(1);
	}
	light->pos = parse_vec3(tokens[1]);
	light->ratio = ft_atof(tokens[2]);
	if (tokens[3])
		light->color = parse_color(tokens[3]);
	else
	{
		light->color.r = 1;
		light->color.g = 1;
		light->color.b = 1;
	}
	scene->lights = *light;
}

void	parse_sphere(char **tokens, t_scene *scene)
{
	t_sphere	*sphere;
	t_object	*object;

	if (ft_num_tokens(tokens) != 4)
	{
		ft_printf("Invalid syntax!!");
		ft_free_all();
		exit(1);
	}
	sphere = ft_malloc(sizeof(t_sphere));
	sphere->center = parse_vec3(tokens[1]);
	sphere->radius = ft_atof(tokens[2]) / 2;
	sphere->color = parse_color(tokens[3]);
	object = ft_malloc(sizeof(t_object));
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
	{
		ft_printf("Invalid syntax!");
		ft_free_all();
		exit(1);
	}
	plane = ft_malloc(sizeof(t_plane));
	plane->color = parse_color(tokens[3]);
	plane->normal = vec_norm(parse_vec3(tokens[2]));
	plane->point = parse_vec3(tokens[1]);
	object = ft_malloc(sizeof(t_object));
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
	{
		ft_printf("Invalid syntax!");
		ft_free_all();
		exit(1);
	}
	cy = ft_malloc(sizeof(t_cylinder));
	cy->pos = parse_vec3(tokens[1]);
	cy->axis = vec_norm(parse_vec3(tokens[2]));
	cy->radius = atof(tokens[3]) / 2.0;
	cy->height = atof(tokens[4]);
	cy->color = parse_color(tokens[5]);
	obj = ft_malloc(sizeof(t_object));
	obj->type = CYLINDER;
	obj->data = cy;
	obj->next = scene->objects;
	scene->objects = obj;
}

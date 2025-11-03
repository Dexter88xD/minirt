/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:39 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/03 14:06:42 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	ft_free_split(char **split)
{
	int	i;

	if (!split)
		return;
	i = 0;
	while (split[i])
		free(split[i++]);
	free(split);
}

int is_valid_num(char *str)
{
	int i;
	int has_dig;
	int has_dot;

	i = 0;
	has_dig = 0;
	has_dot = 0;
	if(str[i] == '-' || str[i] == '+')
		i++;
	while(str[i])
	{
		if(str[i] == '.')
		{
			if(has_dot)
				return 0;
			has_dot = 1;
			i++;
			continue;
		}
		if(!ft_isdigit(str[i]))
			return 0;
		has_dig = 1;
		i++;
	}
	return(has_dig);
}
void ft_error(t_scene *sc,char *msg)
{
	ft_printf("%s\n",msg);
	if (sc && sc->gc)
		ft_free_all(sc->gc);
	exit(1);
}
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
void process_line(char *line)
{
	int i;

	i = 0;
	while(line[i])
	{
		if(line[i] == '\t')
			line[i] = ' ';
		i++;
	}
	i = 0;
	while(line[i] && line[i] != '\n')
		i++;
	line[i] = '\0';
}
int	parse_scene(char *file, t_scene *scene)
{
	int		fd;
	char	*line;

	if (!(check_rt(file)))
		ft_error(scene,"Error\nInvalid file");
	fd = open(file, O_RDONLY);
	if (fd == -1)
		ft_error(scene,"Error\nCannot open file");
	while ((line = get_next_line(fd)))
	{
		process_line(line);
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
	if(!tokens || !tokens[0])
	{
		ft_free_split(tokens);
		ft_error(scene,"Error\nEmpty line");
	}
	if (!(ft_strcmp(tokens[0], "A") == 0 || ft_strcmp(tokens[0], "C") == 0
	|| ft_strcmp(tokens[0], "L") == 0 || ft_strcmp(tokens[0], "sp") == 0
	|| ft_strcmp(tokens[0], "pl") == 0 || ft_strcmp(tokens[0], "cy") == 0))
	{
		ft_free_split(tokens);
		ft_error(scene,"Error\nInvalid identifier");
	}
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
	ft_free_split(tokens);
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

t_color	parse_color(char *str,t_scene *scene)
{
	char	**s;
	t_color	color;

	s = ft_split(str, ',');
	if (!s || ft_num_tokens(s) != 3)
	{
		ft_free_split(s);
		ft_error(scene,"Error\nInvalid color format!");
	}
	if(!is_valid_num(s[0]) || !is_valid_num(s[1]) || !is_valid_num(s[2]))
	{
		ft_free_split(s);
		ft_error(scene,"Error\nInvalid number in color!");
	}
	color.r = ft_atof(s[0]);
	color.g = ft_atof(s[1]);
	color.b = ft_atof(s[2]);
	if (!(color.r >= 0 && color.r <= 255 && color.g >= 0 && color.g <= 255
			&& color.b >= 0 && color.b <= 255))
	{
		ft_free_split(s);
		ft_error(scene,"Error\nColor value out of range!");
	}
	color.r = color.r / 255.0;
	color.g = color.g / 255.0;
	color.b = color.b / 255.0;
	ft_free_split(s);
	return (color);
}

void	parse_ambient(char **tokens, t_scene *scene)
{
	if (scene->ambient.ratio != 0)
		ft_error(scene,"Error\nDuplicate ambient!");
	if (ft_num_tokens(tokens) != 3)
		ft_error(scene,"Error\nInvalid syntax");
	if(!is_valid_num(tokens[1]))
		ft_error(scene,"Error\nInvalid ambient ratio!");
	scene->ambient.ratio = ft_atof(tokens[1]);
	if (scene->ambient.ratio < 0.0 || scene->ambient.ratio > 1.0)
		ft_error(scene,"Error\nInvalid ambient ratio!");
	scene->ambient.color = parse_color(tokens[2],scene);
}

t_vec3	parse_vec3(char *str,t_scene *scene)
{
	char	**s;
	t_vec3	vec;

	s = ft_split(str, ',');
	if (!s || ft_num_tokens(s) != 3)
	{
		ft_free_split(s);
		ft_error(scene,"Error\nInvalid vector format!");
	}
	if(!is_valid_num(s[0]) || !is_valid_num(s[1]) || !is_valid_num(s[2]))
	{
		ft_free_split(s);
		ft_error(scene,"Error\nInvalid number in vector!");
	}
	vec.x = ft_atof(s[0]);
	vec.y = ft_atof(s[1]);
	vec.z = ft_atof(s[2]);
	ft_free_split(s);
	return (vec);
}

void	parse_camera(char **tokens, t_scene *scene)
{
	if(scene->camera.fov != 0)
		ft_error(scene,"Error\nDuplicate camera!");
	if (ft_num_tokens(tokens) != 4)
		ft_error(scene,"Error\nInvalid syntax!");
	scene->camera.pos = parse_vec3(tokens[1],scene);
	scene->camera.dir = parse_vec3(tokens[2],scene);
	if(!is_valid_num(tokens[3]))
		ft_error(scene,"Error\nInvalid FOV!");
	scene->camera.fov = ft_atof(tokens[3]);
	if (scene->camera.fov < 0 || scene->camera.fov > 180)
		ft_error(scene,"Error\nInvalid FOV range!");
	scene->camera.dir = vec_norm(scene->camera.dir);
}

void	parse_light(char **tokens, t_scene *scene)
{
	t_light	*light;

	if (ft_num_tokens(tokens) < 3 || ft_num_tokens(tokens) > 4)
		ft_error(scene,"Error\nInvalid syntax!");
	light = ft_malloc(scene->gc,sizeof(t_light));
	if (!light)
		ft_error(scene,"Error\nMalloc failed!");
	light->pos = parse_vec3(tokens[1],scene);
	if(!is_valid_num(tokens[2]))
		ft_error(scene,"Error\nInvalid brightness!");
	light->ratio = ft_atof(tokens[2]);
	if(light->ratio < 0.0 || light->ratio > 1.0)
		ft_error(scene,"Error\nLight brightness out of range!");
	if (tokens[3])
		light->color = parse_color(tokens[3],scene);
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
		ft_error(scene,"Error\nInvalid syntax!");
	sphere = ft_malloc(scene->gc,sizeof(t_sphere));
	if (!sphere)
		ft_error(scene,"Error\nMalloc failed!");
	sphere->center = parse_vec3(tokens[1],scene);
	if (!is_valid_num(tokens[2]))
		ft_error(scene,"Error\nInvalid sphere diameter!");
	sphere->radius = ft_atof(tokens[2]) / 2;
	if (sphere->radius <= 0)
		ft_error(scene,"Error\nSphere diameter must be positive!");
	sphere->color = parse_color(tokens[3],scene);
	object = ft_malloc(scene->gc,sizeof(t_object));
	if(!object)
		ft_error(scene,"Error\nMalloc failed!");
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
		ft_error(scene,"Error\nInvalid syntax!");
	plane = ft_malloc(scene->gc,sizeof(t_plane));
	if(!plane)
		ft_error(scene,"Error\nMalloc failed!");
	plane->color = parse_color(tokens[3],scene);
	plane->normal = vec_norm(parse_vec3(tokens[2],scene));
	plane->point = parse_vec3(tokens[1],scene);
	object = ft_malloc(scene->gc,sizeof(t_object));
	if (!object)
		ft_error(scene,"Error\nMalloc failed!");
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
		ft_error(scene,"Error\nInvalid syntax!");
	cy = ft_malloc(scene->gc,sizeof(t_cylinder));
	if(!cy)
			ft_error(scene,"Error\nMalloc failed!");
	cy->pos = parse_vec3(tokens[1],scene);
	cy->axis = vec_norm(parse_vec3(tokens[2],scene));
	if (!is_valid_num(tokens[3]) || !is_valid_num(tokens[4]))
		ft_error(scene,"Error\nInvalid cylinder dimensions!");
	cy->radius = ft_atof(tokens[3]) / 2.0;
	cy->height = ft_atof(tokens[4]);
	if (cy->radius <= 0 || cy->height <= 0)
		ft_error(scene,"Error\nCylinder dimensions must be positive!");
	cy->color = parse_color(tokens[5],scene);
	obj = ft_malloc(scene->gc,sizeof(t_object));
	if (!obj)
		ft_error(scene,"Error\nMalloc failed!");
	obj->type = CYLINDER;
	obj->data = cy;
	obj->next = scene->objects;
	scene->objects = obj;
}

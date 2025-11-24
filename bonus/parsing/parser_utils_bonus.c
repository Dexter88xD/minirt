/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 15:11:38 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/24 23:04:52 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

int	parse_scene(char *file, t_scene *scene)
{
	int		fd;
	char	*line;

	// Why do we need to check here?!
	// if (!(check_rt(file)))
	// 	ft_error(scene, "Error: Invalid file");
	fd = open(file, O_RDONLY);
	if (fd == -1)
		ft_error(scene, "Error: Cannot open file");
	line = get_next_line(fd);
	if (line == NULL)
		ft_error(scene, "Error: Empty file");
	while (line)
	{
		process_line(line);
		if (line[0] != '\0')
			parse_line(line, scene);
		else
			free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}

void	parse_line(char *line, t_scene *scene)
{
	char	**tokens;
	char	*trim;

	trim = ft_strtrim_gc(scene, line, " \t\n\r");
	free(line);
	if(!trim || !trim[0])
		return ;
	tokens = ft_split_gc(scene, trim, ' ');
	if (!tokens || !tokens[0])
		ft_error(scene, "Error: Empty line");
	if (!(ft_strcmp(tokens[0], "A") == 0
		|| ft_strcmp(tokens[0], "C") == 0
		|| ft_strcmp(tokens[0], "L") == 0
		|| ft_strcmp(tokens[0], "sp") == 0
		|| ft_strcmp(tokens[0], "pl") == 0
		|| ft_strcmp(tokens[0], "cy") == 0
		))
		ft_error(scene, "Error: Invalid identifier");
	handle_id(tokens, scene);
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

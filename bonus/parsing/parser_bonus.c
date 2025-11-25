/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:39 by mbouyi            #+#    #+#             */
/*   Updated: 2025/11/25 14:45:58 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

int	parse_scene(char *file, t_scene *scene)
{
	int		fd;
	char	*line;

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

void	process_line(char *line)
{
	int	i;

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
}

void	parse_line(char *line, t_scene *scene)
{
	char	**tokens;
	char	*trim;

	trim = ft_strtrim_gc(scene, line, " \t\n\r");
	free(line);
	if (!trim || !trim[0])
		return ;
	tokens = ft_split_gc(scene, trim, ' ');
	if (!tokens || !tokens[0])
		ft_error(scene, "Error: Empty line");
	if (!(ft_strcmp(tokens[0], "A") == 0 || ft_strcmp(tokens[0], "C") == 0
			|| ft_strcmp(tokens[0], "L") == 0 || ft_strcmp(tokens[0], "sp") == 0
			|| ft_strcmp(tokens[0], "pl") == 0 || ft_strcmp(tokens[0],
				"cy") == 0))
		ft_error(scene, "Error: Invalid identifier");
	handle_id(tokens, scene);
}

void	handle_id(char **tokens, t_scene *scene)
{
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

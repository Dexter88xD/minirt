/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:05 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/01 11:29:00 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

static void	initialise_scene_view(t_view *view, t_scene *scene)
{
	view->width = WIDTH;
	view->height = HEIGHT;
	scene->objects = NULL;
	scene->ambient.ratio = 0;
}

int	main(int argc, char **argv)
{
	char	*file_path;
	t_scene	scene;
	t_view	view;
	t_mlx	*mlx;

	if (argc < 2)
		return (ft_printf("minirt: usage: ./minirt <scene.rt>\n"), -1);
	file_path = argv[1];
	if (!check_rt(file_path))
		return (ft_printf("Error: File not found or not .rt file\n"), -1);
	memset(&scene, 0, sizeof(scene));
	initialise_scene_view(&view, &scene);
	if (parse_scene(file_path, &scene))
		return (ft_printf("Error: Failed to parse scene\n"), -1);
	else
		ft_printf("parsing was successful!\n");
	// print_scene_data(&scene);
	init_scene(&scene, &view);
	mlx = mlx_setup(WIDTH, HEIGHT, "MiniRT");
	if (!mlx)
		return (ft_printf("Failed to initialize MiniLibX\n"), -1);
	render_scene(&scene, mlx->img, &view);
	mlx_display(mlx);
	return (0);
}

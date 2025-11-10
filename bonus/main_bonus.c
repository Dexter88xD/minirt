/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:05 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/10 09:17:45 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

static void	initialise_scene_view(t_view *view, t_scene *scene)
{
	view->width = WIDTH;
	view->height = HEIGHT;
	view->scale = 0;
	view->aspect = 0;
	scene->objects = NULL;
	scene->lights = NULL;
	scene->ambient.ratio = 0;
	scene->ambient.color = (t_color){0, 0, 0};
	scene->camera.basis.u = (t_vec3){0, 0, 0};
	scene->camera.basis.v = (t_vec3){0, 0, 0};
	scene->camera.basis.w = (t_vec3){0, 0, 0};
	scene->camera.dir = (t_vec3){0, 0, 0};
	scene->camera.fov = 0;
	scene->camera.pos = (t_vec3){0, 0, 0};
}

int	main(int argc, char **argv)
{
	char		*file_path;
	t_scene		scene;
	t_view		view;
	t_mlx		*mlx;
	t_gc_node	gc;

	if (argc < 2)
		ft_error(NULL, "minirt: usage: ./minirt <scene.rt>");
	file_path = argv[1];
	if (!check_rt(file_path))
		ft_error(NULL, "Error: File not found or not .rt file");
	gc_init(&gc);
	scene.gc = &gc;
	initialise_scene_view(&view, &scene);
	if (parse_scene(file_path, &scene))
		ft_error(&scene, "Error: Failed to parse scene");
	init_scene(&scene, &view);
	mlx = mlx_setup(scene.gc, WIDTH, HEIGHT, "MiniRT");
	if (!mlx)
		ft_error(&scene, "Failed to initialize MiniLibX");
	render_scene(&scene, mlx->img, &view);
	mlx_display(mlx);
	return (0);
}

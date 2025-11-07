/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:05 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/07 17:26:16 by mbouyi           ###   ########.fr       */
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
// static void print_spheres(t_scene *scene)
// {
// 	t_object *obj;
// 	t_sphere *sp;

// 	obj = scene->objects;
// 	while (obj)
// 	{
// 		if (obj->type == SPHERE)
// 		{
// 			sp = (t_sphere *)obj->data;
// 			printf("🟢 Sphere:\n");
// 			printf("  Center: ");
// 			print_vec3(sp->center);
// 			printf("  Radius: %.2f\n", sp->radius);
// 			printf("  ");
// 			print_color(sp->color);
// 			printf("  Specular k_s: %.2f\n", sp->k_s);
// 			printf("  Shininess: %.2f\n", sp->shininess);
// 			printf("-----------------------------\n");
// 		}
// 		obj = obj->next;
// 	}
// }

// int main(int argc, char **argv)
// {
// 	t_scene		scene;
// 	t_gc_node	gc;

// 	if (argc < 2)
// 	{
// 		printf("Usage: ./test_spheres <scene.rt>\n");
// 		return (1);
// 	}
// 	gc_init(&gc);
// 	memset(&scene, 0, sizeof(scene));
// 	scene.gc = &gc;

// 	if (parse_scene(argv[1], &scene))
// 		ft_error(&scene, "Error: Failed to parse scene");
// 	else
// 		printf("✅ Parsing successful!\n\n");

// 	print_spheres(&scene);
// 	ft_free_all(&gc);
// 	return (0);
// }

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
	memset(&scene, 0, sizeof(scene));
	scene.gc = &gc;
	initialise_scene_view(&view, &scene);
	if (parse_scene(file_path, &scene))
		ft_error(&scene, "Error: Failed to parse scene");
	else
		ft_printf("parsing was successful!\n");
	// print_scene_data(&scene);
	init_scene(&scene, &view);
	mlx = mlx_setup(scene.gc, WIDTH, HEIGHT, "MiniRT");
	if (!mlx)
		ft_error(&scene, "Failed to initialize MiniLibX");
	render_scene(&scene, mlx->img, &view);
	mlx_display(mlx);
	ft_free_all(&gc);
	return (0);
}

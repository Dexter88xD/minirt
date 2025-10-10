/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:05 by sohamdan          #+#    #+#             */
/*   Updated: 2025/10/10 15:32:06 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	main(int argc, char **argv)
{
	int				fd;
	char			*file_path;
	t_camera		cam;
	t_view			view;
	t_scene			scene;
	t_mlx			*mlx;
	static t_sphere	sphere1;
	static t_sphere	sphere2;
	static t_sphere	sphere3;
	static t_sphere	sphere4;
	static t_object	obj1;
	static t_object	obj2;
	static t_object	obj3;
	static t_object	obj4;

	if (argc != 2)
		return (ft_printf("minirt: must provide a file\n"), -1);
	file_path = argv[1];
	fd = open(file_path, O_RDWR);
	if (fd == -1 || !check_rt(file_path))
		return (ft_printf("Error\nFile not found or not .rt file\n"), -1);
	close(fd);
	view.width = WIDTH;
	view.height = HEIGHT;
	cam.pos = (t_vec3){0, 0, 0};
	cam.dir = (t_vec3){0, 0, 1};
	cam.fov = 70;
	sphere1.center = (t_vec3){0, 0, 20};
	sphere1.color = (t_color){1.0, 0.0, 0.0};
	sphere1.radius = 4;
	sphere2.center = (t_vec3){-8, 0, 25};
	sphere2.color = (t_color){0.0, 1.0, 0.0};
	sphere2.radius = 4;
	sphere3.center = (t_vec3){8, 0, 25};
	sphere3.color = (t_color){0.0, 0.0, 1.0};
	sphere3.radius = 4;
	sphere4.center = (t_vec3){0, 8, 25};
	sphere4.color = (t_color){1.0, 0.0, 1.0};
	sphere4.radius = 4;
	obj1.type = SPHERE;
	obj1.data = &sphere1;
	obj1.next = &obj2;
	obj2.type = SPHERE;
	obj2.data = &sphere2;
	obj2.next = &obj3;
	obj3.type = SPHERE;
	obj3.data = &sphere3;
	obj3.next = &obj4;
	obj4.type = SPHERE;
	obj4.data = &sphere4;
	obj4.next = NULL;
	scene.ambient.color.r = 1;
	scene.ambient.color.g = 1;
	scene.ambient.color.b = 1;
	scene.ambient.ratio = 0.2;
	scene.lights.pos.x = 5;
	scene.lights.pos.y = 25;
	scene.lights.pos.z = 60;
	scene.lights.ratio = 0.9;
	scene.lights.color.r = 1;
	scene.lights.color.g = 1;
	scene.lights.color.b = 1;
	scene.camera = cam;
	scene.objects = &obj1;
	init_scene(&scene, &view);
	mlx = mlx_setup(WIDTH, HEIGHT, "Ray Test");
	if (!mlx)
		return (ft_printf("Failed to initialize MiniLibX\n"), -1);
	render_scene(&scene, mlx->img, &view);
	mlx_display(mlx);
	return (0);
}

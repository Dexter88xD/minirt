#include "minirt.h"

#define WIDTH 1200
#define HEIGHT 900

int	color_to_int(t_color c)
{
	int	r;
	int	g;
	int	b;

	// Clamp each value between 0 and 1
	if (c.r < 0)
		c.r = 0;
	if (c.r > 1)
		c.r = 1;
	if (c.g < 0)
		c.g = 0;
	if (c.g > 1)
		c.g = 1;
	if (c.b < 0)
		c.b = 0;
	if (c.b > 1)
		c.b = 1;
	// Convert to 0–255 range
	r = (int)(c.r * 255.999);
	g = (int)(c.g * 255.999);
	b = (int)(c.b * 255.999);
	// Combine into one integer
	return (r << 16 | g << 8 | b);
}

int	main(int argc, char **argv)
{
	int			fd;
	char		*file_path;
	t_view		view;
	t_camera	cam;
	t_sphere	sphere;
	t_object	objects;
	t_scene		scene;
	t_ray		ray;
	t_hit		rec;
	bool		hit;
	void		*mlx;
	void		*win;
	int			color;
	int			i;
	int			j;

	if (argc != 2)
		return (ft_printf("minirt: must provide a file\n"), -1);
	file_path = argv[1];
	fd = open(file_path, O_RDWR);
	if (fd == -1 || !check_rt(file_path))
		return (ft_printf("Error\nFile not found or not .rt file\n"), -1);
	close(fd);
	view.width = WIDTH;
	view.height = HEIGHT;
	cam.pos.x = 0;
	cam.pos.y = 0;
	cam.pos.z = 0;
	cam.dir.x = 0;
	cam.dir.y = 0;
	cam.dir.z = 1;
	cam.fov = 70;
	sphere.center.x = 0;
	sphere.center.y = 0;
	sphere.center.z = 20;
	sphere.radius = 5;
	sphere.color.r = 1.0;
	sphere.color.g = 0.0;
	sphere.color.b = 0.0;
	objects.data = &sphere;
	objects.type = SPHERE;
	objects.next = NULL;
	scene.camera = cam;
	scene.objects = &objects;
	init_scene(&scene, &view);
	mlx = mlx_init();
	win = mlx_new_window(mlx, WIDTH, HEIGHT, "Ray Test");
	i = 0;
	while (i < view.width)
	{
		j = 0;
		while (j < view.height)
		{
			ray = ray_from_camera(i, j, &scene, &view);
			hit = hit_sphere(ray, &sphere, &rec);
			if (hit == true)
			{
				color = color_to_int(sphere.color);
				mlx_pixel_put(mlx, win, i, j, color);
			}
			j++;
		}
		printf("\n");
		i++;
	}
	mlx_loop(mlx);
	return (0);
}

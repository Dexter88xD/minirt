#include "minirt.h"

int	main(int argc, char **argv)
{
	int		fd;
	char	*file_path;

	if (argc != 2)
		return (ft_printf("minirt: must provide a file\n"), -1);
	file_path = argv[1];
	fd = open(file_path, O_RDWR);
	if (fd == -1 || !check_rt(file_path))
		return (ft_printf("Error\nFile not found or not .rt file\n"), -1);
	close(fd);
	printf("testing math operations:\n");
	test_math_utils();
	printf("\n*******************************************************\n\n");
	printf("testing init scence and camera operations:\n\n");
	test_init_scene();
	printf("\n*******************************************************\n\n");
	printf("testing outputing rays:\n\n");
	test_ray_generation();
	return (0);
}
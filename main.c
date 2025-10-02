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
	test_math_utils();
	return (0);
}

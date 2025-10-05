#include "minirt.h"

t_mlx	*mlx_setup(int width, int height, const char *title)
{
	t_mlx	*mlx;
	t_img	*img;

	mlx = malloc(sizeof(t_mlx));
	if (!mlx)
		return (NULL);
	img = malloc(sizeof(t_img));
	if (!img)
		return (free(mlx), NULL);
	mlx->mlx = mlx_init();
	if (!mlx->mlx)
		return (free(img), free(mlx), NULL);
	mlx->win = mlx_new_window(mlx->mlx, width, height, (char *)title);
	if (!mlx->win)
		return (free(img), free(mlx), NULL);
	img->ptr = mlx_new_image(mlx->mlx, width, height);
	if (!img->ptr)
		return (free(img), free(mlx), NULL);
	img->addr = mlx_get_data_addr(img->ptr, &img->bpp, &img->l_len, &img->endn);
	mlx->img = img;
	return (mlx);
}

void	mlx_display(t_mlx *mlx)
{
	if (!mlx || !mlx->mlx || !mlx->win || !mlx->img || !mlx->img->ptr)
		return ;
	mlx_put_image_to_window(mlx->mlx, mlx->win, mlx->img->ptr, 0, 0);
	mlx_loop(mlx->mlx);
}

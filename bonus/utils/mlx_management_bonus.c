/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_management_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:17:20 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/09 19:41:57 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minirt_bonus.h"

int	handle_close(t_mlx *mlx)
{
	if (!mlx)
		return (0);
	if (mlx->img && mlx->img->ptr)
		mlx_destroy_image(mlx->mlx, mlx->img->ptr);
	if (mlx->win)
		mlx_destroy_window(mlx->mlx, mlx->win);
	if (mlx->gc)
	{
		mlx_destroy_display(mlx->mlx);
		free(mlx->mlx);
		ft_free_all(mlx->gc);
	}
	exit(0);
}

int	handle_key(int keycode, t_mlx *mlx)
{
	if (keycode == KEY_ESC)
		handle_close(mlx);
	return (0);
}

t_mlx	*mlx_setup(t_gc_node *gc, int width, int height, const char *title)
{
	t_mlx	*mlx;
	t_img	*img;

	mlx = ft_malloc(gc, sizeof(t_mlx));
	if (!mlx)
		return (NULL);
	mlx->gc = gc;
	img = ft_malloc(gc, sizeof(t_img));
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
	mlx_hook(mlx->win, EVENT_DESTROY_NOTIFY, 0, handle_close, mlx);
	mlx_hook(mlx->win, EVENT_KEY_PRESS, 1L << 0, handle_key, mlx);
	return (mlx);
}

void	mlx_display(t_mlx *mlx)
{
	if (!mlx || !mlx->mlx || !mlx->win || !mlx->img || !mlx->img->ptr)
		return ;
	mlx_put_image_to_window(mlx->mlx, mlx->win, mlx->img->ptr, 0, 0);
	mlx_loop(mlx->mlx);
}

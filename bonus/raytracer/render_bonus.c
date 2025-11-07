/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:00 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/07 17:05:47 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minirt_bonus.h"

void	my_mlx_pixel_put(t_img *data, int x, int y, int color)
{
	char	*dst;

	// revise how it works
	dst = data->addr + (y * data->l_len + x * (data->bpp / 8));
	*(unsigned int *)dst = color;
}

void	put_pixel(t_img *img, int x, int y, t_color color)
{
	int	pixel;

	pixel = color_to_int(color);
	my_mlx_pixel_put(img, x, y, pixel);
}

void	render_scene(t_scene *scene, t_img *img, t_view *view)
{
	int		i;
	int		j;
	t_ray	ray;
	t_hit	rec;

	i = 0;
	while (i < view->width)
	{
		j = 0;
		while (j < view->height)
		{
			ray = ray_from_camera(i, j, scene, view);
			if (hit_scene(ray, scene, &rec))
			{
				shade(scene, &rec);
				put_pixel(img, i, j, rec.color);
			}
			j++;
		}
		i++;
	}
}

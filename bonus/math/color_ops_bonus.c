/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_ops_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:14 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/07 17:04:08 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minirt_bonus.h"

t_color	color_add(t_color a, t_color b)
{
	t_color	result;

	result.r = a.r + b.r;
	result.g = a.g + b.g;
	result.b = a.b + b.b;
	return (result);
}

t_color	color_mul(t_color a, t_color b)
{
	t_color	result;

	result.r = a.r * b.r;
	result.g = a.g * b.g;
	result.b = a.b * b.b;
	return (result);
}

t_color	color_scale(t_color c, double s)
{
	t_color	result;

	result.r = c.r * s;
	result.g = c.g * s;
	result.b = c.b * s;
	return (result);
}

t_color	color_clamp(t_color c)
{
	t_color	result;

	result.r = fmax(0.0, fmin(1.0, c.r));
	result.g = fmax(0.0, fmin(1.0, c.g));
	result.b = fmax(0.0, fmin(1.0, c.b));
	return (result);
}

int	color_to_int(t_color c)
{
	t_color	clamped;
	int		r;
	int		g;
	int		b;

	clamped = color_clamp(c);
	r = (int)(clamped.r * 255.999);
	g = (int)(clamped.g * 255.999);
	b = (int)(clamped.b * 255.999);
	return ((r << 16) | (g << 8) | b);
}

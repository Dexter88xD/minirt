/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_cylinder_util_bonus.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 17:16:00 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/07 17:06:04 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minirt_bonus.h"

void	initialise_info(t_quad *q, t_info *info)
{
	info->t[0] = (-q->b - sqrt(q->delta)) / (2 * q->a);
	info->t[1] = (-q->b + sqrt(q->delta)) / (2 * q->a);
	info->valid[0] = false;
	info->valid[1] = false;
	info->valid[2] = false;
	info->valid[3] = false;
}

void	valid_height(t_cylinder *c, t_info *info, int i, double y)
{
	t_vec3	pc;

	if (y >= -c->height / 2 && y <= c->height / 2)
	{
		pc = vec_scale(c->axis, vec_dot(vec_sub(info->p[i], c->pos), c->axis));
		info->n[i] = vec_norm(vec_sub(vec_sub(info->p[i], c->pos), pc));
		info->valid[i] = true;
	}
}

int	valid_points(t_info *info)
{
	double	min_t;
	int		which;
	int		i;

	min_t = INFINITY;
	i = 0;
	which = -1;
	while (i < 4)
	{
		if (info->valid[i] && info->t[i] < min_t)
		{
			min_t = info->t[i];
			which = i;
		}
		i++;
	}
	return (which);
}

void	caps_helper(t_ray ray, t_cylinder *c, t_info *info, t_caps *caps)
{
	caps->c1 = vec_add(c->pos, vec_scale(c->axis, c->height / 2));
	caps->c2 = vec_sub(c->pos, vec_scale(c->axis, c->height / 2));
	caps->po = vec_sub(caps->c1, ray.orig);
	info->t[2] = vec_dot(caps->po, c->axis) / caps->denom;
	info->p[2] = vec_add(ray.orig, vec_scale(ray.dir, info->t[2]));
	caps->po = vec_sub(caps->c2, ray.orig);
	info->t[3] = vec_dot(caps->po, c->axis) / caps->denom;
	info->p[3] = vec_add(ray.orig, vec_scale(ray.dir, info->t[3]));
}

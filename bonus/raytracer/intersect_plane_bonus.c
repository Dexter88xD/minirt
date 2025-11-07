/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_plane_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 16:05:10 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/07 17:05:21 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minirt_bonus.h"

bool	hit_plane(t_ray ray, t_plane *p, t_hit *rec)
{
	double	denom;
	double	t;
	t_vec3	po;

	denom = vec_dot(ray.dir, p->normal);
	if (fabs(denom) < __DBL_EPSILON__)
		return (false);
	po = vec_sub(p->point, ray.orig);
	t = vec_dot(po, p->normal) / denom;
	if (t < 0)
		return (false);
	rec->t = t;
	rec->point = vec_add(ray.orig, vec_scale(ray.dir, t));
	if (denom > 0)
		rec->normal = vec_negate(p->normal);
	else
		rec->normal = p->normal;
	rec->color = p->color;
	return (true);
}

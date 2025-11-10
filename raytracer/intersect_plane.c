/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_plane.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 16:05:10 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/10 22:22:30 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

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
	rec->normal = p->normal;
	rec->color = p->color;
	return (true);
}

// bool	hit_plane(t_ray ray, t_plane *p, t_hit *hit)
// {
// 	double	d;
// 	double	t;
// 	t_vec3	o;

// 	d = vec_dot(p->normal, ray.dir);
// 	o = vec_sub(p->point, ray.orig);
// 	t = vec_dot(p->normal, o) / d;
// 	if (t < 0)
// 		return (false);
// 	hit->t = t;
// 	hit->point = vec_add(ray.orig, vec_scale(ray.dir, t));
// 	hit->normal = vec_norm(p->normal);
// 	hit->color = p->color;
// 	hit->type = PLANE;
// 	return (true);
// }

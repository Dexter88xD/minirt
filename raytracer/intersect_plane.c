/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_plane.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 16:05:10 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/20 22:31:39 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

bool	hit_plane(t_ray ray, t_plane *p, t_hit *hit)
{
	double	d;
	double	t;
	t_vec3	o;

	d = vec_dot(p->normal, ray.dir);
	if (fabs(d) < __DBL_EPSILON__)
		return (false);
	o = vec_sub(p->point, ray.orig);
	t = vec_dot(p->normal, o) / d;
	if (t < 0)
		return (false);
	hit->t = t;
	hit->point = vec_add(ray.orig, vec_scale(ray.dir, t));
	hit->normal = p->normal;
	hit->color = p->color;
	return (true);
}

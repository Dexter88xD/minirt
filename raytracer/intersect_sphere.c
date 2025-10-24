/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_sphere.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:46 by sohamdan          #+#    #+#             */
/*   Updated: 2025/10/24 23:37:38 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static bool fill_hit(t_ray ray, t_sphere *sphere, t_hit *rec, t_quad *q)
{
	double t1;
	double t2;

	t1 = (-q->b - sqrt(q->delta)) / (2 * q->a);
	t2 = (-q->b + sqrt(q->delta)) / (2 * q->a);
	if (t1 > 0)
	{
		rec->t = t1;
		rec->point = vec_add(ray.orig, vec_scale(ray.dir, t1));
		rec->normal = vec_norm(vec_sub(rec->point, sphere->center));
		/* Ensure the recorded normal faces against the incoming ray for
		   consistent shading (same convention as plane hits). */
		if (vec_dot(ray.dir, rec->normal) > 0)
			rec->normal = vec_negate(rec->normal);
		rec->color = sphere->color;
		rec->type = SPHERE;
	}
	else if (t2 > 0)
	{
		rec->t = t2;
		rec->point = vec_add(ray.orig, vec_scale(ray.dir, t2));
		rec->normal = vec_norm(vec_sub(rec->point, sphere->center));
		if (vec_dot(ray.dir, rec->normal) > 0)
			rec->normal = vec_negate(rec->normal);
		rec->color = sphere->color;
		rec->type = SPHERE;
	}
	else
		return (false);
	return (true);
}

bool hit_sphere(t_ray ray, t_sphere *sphere, t_hit *rec)
{
	t_vec3 oc;
	t_quad q;

	oc = vec_sub(ray.orig, sphere->center);
	q.a = vec_dot(ray.dir, ray.dir);
	q.b = 2.0 * vec_dot(ray.dir, oc);
	q.c = vec_dot(oc, oc) - sphere->radius * sphere->radius;
	q.delta = q.b * q.b - 4.0 * q.a * q.c;
	if (q.delta < 0)
		return (false);
	return (fill_hit(ray, sphere, rec, &q));
}

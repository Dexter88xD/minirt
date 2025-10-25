/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_cylinder.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 11:03:42 by sohamdan          #+#    #+#             */
/*   Updated: 2025/10/25 01:27:58 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static bool	fill_hit(t_ray ray, t_cylinder *c, t_hit *rec, t_quad *q)
{
	double	t1;
	double	t2;

	t1 = (-q->b - sqrt(q->delta)) / (2 * q->a);
	t2 = (-q->b + sqrt(q->delta)) / (2 * q->a);
	if (t1 > 0)
	{
		rec->t = t1;
		rec->point = vec_add(ray.orig, vec_scale(ray.dir, t1));
		rec->normal = vec_norm(vec_sub(vec_sub(rec->point, c->pos),
					vec_scale(c->axis, vec_dot(vec_sub(rec->point, c->pos),
							c->axis))));
		/* Make normal face against the incoming ray for consistent lighting */
		if (vec_dot(ray.dir, rec->normal) > 0)
			rec->normal = vec_negate(rec->normal);
		rec->color = c->color;
		rec->type = CYLINDER;
	}
	else if (t2 > 0)
	{
		rec->t = t2;
		rec->point = vec_add(ray.orig, vec_scale(ray.dir, t2));
		rec->normal = vec_norm(vec_sub(vec_sub(rec->point, c->pos),
					vec_scale(c->axis, vec_dot(vec_sub(rec->point, c->pos),
							c->axis))));
		if (vec_dot(ray.dir, rec->normal) > 0)
			rec->normal = vec_negate(rec->normal);
		rec->color = c->color;
		rec->type = CYLINDER;
	}
	else
		return (false);
	return (true);
}

bool	hit_cylinder(t_ray ray, t_cylinder *c, t_hit *rec)
{
	t_vec3	oc;
	t_vec3	d;
	t_vec3	m;
	t_quad	q;

	oc = vec_sub(ray.orig, c->pos);
	d = vec_sub(ray.dir, vec_scale(c->axis, vec_dot(ray.dir, c->axis)));
	m = vec_sub(oc, vec_scale(c->axis, vec_dot(oc, c->axis)));
	q.a = vec_dot(d, d);
	q.b = 2.0 * vec_dot(d, m);
	q.c = vec_dot(m, m) - c->radius * c->radius;
	q.delta = q.b * q.b - 4.0 * q.a * q.c;
	if (q.delta < 0)
		return (false);
	return (fill_hit(ray, c, rec, &q));
}

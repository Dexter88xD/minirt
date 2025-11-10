/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_sphere.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:46 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/10 22:22:24 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	fill_helper(t_ray ray, t_sphere *sphere, t_hit *rec, double t)
{
	rec->t = t;
	rec->point = vec_add(ray.orig, vec_scale(ray.dir, t));
	rec->normal = vec_norm(vec_sub(rec->point, sphere->center));
	rec->color = sphere->color;
	rec->type = SPHERE;
}

static bool	fill_hit(t_ray ray, t_sphere *sphere, t_hit *rec, t_quad *q)
{
	double	t1;
	double	t2;

	t1 = (-q->b - sqrt(q->delta)) / (2 * q->a);
	t2 = (-q->b + sqrt(q->delta)) / (2 * q->a);
	if (t1 > 0)
		fill_helper(ray, sphere, rec, t1);
	else if (t2 > 0)
		fill_helper(ray, sphere, rec, t2);
	else
		return (false);
	return (true);
}

bool	hit_sphere(t_ray ray, t_sphere *sphere, t_hit *rec)
{
	t_vec3	oc;
	t_quad	q;

	oc = vec_sub(ray.orig, sphere->center);
	q.a = vec_dot(ray.dir, ray.dir);
	q.b = 2.0 * vec_dot(ray.dir, oc);
	q.c = vec_dot(oc, oc) - sphere->radius * sphere->radius;
	q.delta = q.b * q.b - 4.0 * q.a * q.c;
	if (q.delta < 0)
		return (false);
	return (fill_hit(ray, sphere, rec, &q));
}

// double	closest_t(double t1, double t2)
// {
// 	if (t1 > 0 && t2 > 0)
// 	{
// 		if (t1 > t2)
// 			return (t2);
// 		else
// 			return (t1);
// 	}
// 	else if (t1 > 0)
// 		return (t1);
// 	else if (t2 > 0)
// 		return (t2);
// 	else
// 		return (-1);
// }

// bool	hit_sphere(t_ray ray, t_sphere *sphere, t_hit *rec)
// {
// 	t_vec3	oc;
// 	t_quad	q;
// 	double	t;

// 	oc = vec_sub(ray.orig, sphere->center);
// 	q.a = vec_dot(ray.dir, ray.dir);
// 	q.b = 2.0 * vec_dot(ray.dir, oc);
// 	q.c = vec_dot(oc, oc) - sphere->radius * sphere->radius;
// 	q.delta = q.b * q.b - 4 * q.a * q.c;
// 	if (q.delta < 0)
// 		return (false);
// 	t = closest_t((-q.b - sqrt(q.delta)) / (2 * q.a), (-q.b + sqrt(q.delta))
// 			/ (2 * q.a));
// 	if (t < 0)
// 		return (false);
// 	rec->t = t;
// 	rec->point = vec_add(ray.orig, vec_scale(ray.dir, t));
// 	rec->normal = vec_norm(vec_sub(rec->point, sphere->center));
// 	if (vec_dot(ray.dir, rec->normal) > 0)
// 		rec->normal = vec_negate(rec->normal);
// 	rec->color = sphere->color;
// 	rec->type = SPHERE;
// 	return (true);
// }

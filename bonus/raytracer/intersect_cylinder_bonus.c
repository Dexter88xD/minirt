/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_cylinder_bonus.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 11:03:42 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/07 17:05:18 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minirt_bonus.h"

static void	calculate_sides(t_ray ray, t_cylinder *c, t_info *info)
{
	double	y;

	if (info->t[0] > 0)
	{
		info->p[0] = vec_add(ray.orig, vec_scale(ray.dir, info->t[0]));
		y = vec_dot(vec_sub(info->p[0], c->pos), c->axis);
		valid_height(c, info, 0, y);
	}
	if (info->t[1] > 0)
	{
		info->p[1] = vec_add(ray.orig, vec_scale(ray.dir, info->t[1]));
		y = vec_dot(vec_sub(info->p[1], c->pos), c->axis);
		valid_height(c, info, 1, y);
	}
}

static void	calculate_caps(t_ray ray, t_cylinder *c, t_info *info)
{
	t_caps	caps;

	caps.denom = vec_dot(ray.dir, c->axis);
	if (fabs(caps.denom) > 1e-6)
	{
		caps_helper(ray, c, info, &caps);
		caps.d1 = vec_len(vec_sub(info->p[2], caps.c1));
		if (info->t[2] > 0 && caps.d1 * caps.d1 <= c->radius * c->radius)
		{
			info->n[2] = c->axis;
			info->valid[2] = true;
		}
		caps.d2 = vec_len(vec_sub(info->p[3], caps.c2));
		if (info->t[3] > 0 && caps.d2 * caps.d2 <= c->radius * c->radius)
		{
			info->n[3] = vec_negate(c->axis);
			info->valid[3] = true;
		}
	}
}

static bool	fill_hit(t_ray ray, t_cylinder *c, t_hit *rec, t_quad *q)
{
	t_info	info;
	int		which;

	initialise_info(q, &info);
	calculate_sides(ray, c, &info);
	calculate_caps(ray, c, &info);
	which = valid_points(&info);
	if (which == -1)
		return (false);
	rec->t = info.t[which];
	rec->point = info.p[which];
	rec->normal = info.n[which];
	/* Ensure the recorded normal faces against the incoming ray for
		consistent shading (same convention as plane hits). */
	if (vec_dot(ray.dir, rec->normal) > 0)
		rec->normal = vec_negate(rec->normal);
	rec->color = c->color;
	rec->type = CYLINDER;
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

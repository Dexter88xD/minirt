/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lighting_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:10 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/07 17:10:47 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minirt_bonus.h"

static bool	block_scene(t_ray ray, t_scene *scene, double l_dist)
{
	t_hit		temp;
	bool		block;
	t_object	*obj;

	block = false;
	obj = scene->objects;
	while (obj)
	{
		if (hit_object(ray, obj, &temp))
		{
			if (temp.t > 0 && temp.t < l_dist)
				return (true);
		}
		obj = obj->next;
	}
	return (block);
}

bool	shadowed(t_scene *sc, t_hit *rec, t_vec3 l)
{
	t_ray	shadow_ray;
	double	light_dist;

	shadow_ray.orig = vec_add(rec->point, vec_scale(rec->normal, 1e-6));
	shadow_ray.dir = l;
	light_dist = vec_len(vec_sub(sc->lights->pos, rec->point));
	return (block_scene(shadow_ray, sc, light_dist));
}

void	shade(t_scene *sc, t_hit *rec)
{
	t_vec3	l;
	t_color	ambient;
	t_color	diffuse;
	double	lambert;

	ambient = color_mul(sc->ambient.color, rec->color);
	ambient = color_scale(ambient, sc->ambient.ratio);
	l = vec_norm(vec_sub(sc->lights->pos, rec->point));
	if (shadowed(sc, rec, l) == true)
		rec->color = ambient;
	else
	{
		lambert = fmax(0.0, vec_dot(rec->normal, l));
		diffuse = color_mul(sc->lights->color, rec->color);
		diffuse = color_scale(diffuse, lambert);
		diffuse = color_scale(diffuse, sc->lights->ratio);
		rec->color = color_add(ambient, diffuse);
	}
}

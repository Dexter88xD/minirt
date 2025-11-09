/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lighting_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:10 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/09 18:16:38 by mbouyi           ###   ########.fr       */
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

bool	shadowed(t_scene *sc, t_light *temp, t_hit *rec, t_vec3 l)
{
	bool	ret;
	double	light_dist;
	t_ray	shadow_ray;

	shadow_ray.orig = vec_add(rec->point, vec_scale(rec->normal, 1e-6));
	shadow_ray.dir = l;
	light_dist = vec_len(vec_sub(temp->pos, rec->point));
	ret = block_scene(shadow_ray, sc, light_dist);
	return (ret);
}

static t_color	specular_light(t_scene *sc, t_light *temp, t_hit *rec, t_vec3 l)
{
	t_vec3	v;
	t_vec3	r;
	double	dot_r;
	t_color	specular;

	v = vec_norm(vec_sub(sc->camera.pos, rec->point));
	r = vec_scale(vec_scale(rec->normal, vec_dot(rec->normal, l)), 2);
	r = vec_norm(vec_sub(r, l));
	dot_r = fmax(0.0, vec_dot(r, v));
	specular = color_scale(temp->color, rec->k_s);
	specular = color_scale(specular, pow(dot_r, rec->shininess));
	return (specular);
}

static t_color	diffuse_light(t_light *temp, t_hit *rec, t_vec3 l)
{
	double	lambert;
	t_color	diffuse;

	diffuse = (t_color){0, 0, 0};
	lambert = fmax(0.0, vec_dot(rec->normal, l));
	diffuse = color_mul(temp->color, rec->color);
	diffuse = color_scale(diffuse, lambert);
	diffuse = color_scale(diffuse, temp->ratio);
	return (diffuse);
}

void	shade(t_scene *sc, t_hit *rec)
{
	t_vec3	l;
	t_light	*temp;
	t_color	ambient;
	t_color	diffuse;
	t_color	specular;

	temp = sc->lights;
	diffuse = (t_color){0, 0, 0};
	specular = (t_color){0, 0, 0};
	ambient = color_mul(sc->ambient.color, rec->color);
	ambient = color_scale(ambient, sc->ambient.ratio);
	while (temp)
	{
		l = vec_norm(vec_sub(temp->pos, rec->point));
		if (shadowed(sc, temp, rec, l) == false)
		{
			diffuse = color_add(diffuse, diffuse_light(temp, rec, l));
			specular = color_add(specular, specular_light(sc, temp, rec, l));
		}
		temp = temp->next;
	}
	rec->color = color_add(color_add(ambient, diffuse), specular);
}

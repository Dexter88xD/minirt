/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersections_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:49 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/01 11:29:00 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

void	find_closest(double *closest, bool *hit, t_hit *rec, t_hit *temp)
{
	if (temp->t < *closest)
	{
		*closest = temp->t;
		*rec = *temp;
		*hit = true;
	}
}

bool	hit_object(t_ray ray, t_object *obj, t_hit *rec)
{
	if (obj->type == SPHERE)
		return (hit_sphere(ray, obj->data, rec));
	else if (obj->type == PLANE)
		return (hit_plane(ray, obj->data, rec));
	else if (obj->type == CYLINDER)
		return (hit_cylinder(ray, obj->data, rec));
	return (false);
}

bool	hit_scene(t_ray ray, t_scene *scene, t_hit *rec)
{
	t_hit		temp;
	bool		hit;
	double		closest;
	t_object	*obj;

	closest = INFINITY;
	hit = false;
	obj = scene->objects;
	while (obj)
	{
		if (hit_object(ray, obj, &temp))
			find_closest(&closest, &hit, rec, &temp);
		obj = obj->next;
	}
	return (hit);
}

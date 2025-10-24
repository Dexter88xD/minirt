/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersections.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:49 by sohamdan          #+#    #+#             */
/*   Updated: 2025/10/23 21:39:52 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	check_closest(double *closest, bool *hit, t_hit *rec, t_hit *temp)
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
	t_hit	temp;
	bool	hit;
	double	closest;

	closest = INFINITY;
	hit = false;
	while (obj)
	{
		if (obj->type == SPHERE && hit_sphere(ray, obj->data, &temp))
			check_closest(&closest, &hit, rec, &temp);
		else if (obj->type == PLANE && hit_plane(ray, obj->data, &temp))
			check_closest(&closest, &hit, rec, &temp);
		else if (obj->type == CYLINDER && hit_cylinder(ray, obj->data, &temp))
			check_closest(&closest, &hit, rec, &temp);
		obj = obj->next;
	}
	return (hit);
}

bool	hit_scene(t_ray ray, t_scene *scene, t_hit *rec)
{
	return (hit_object(ray, scene->objects, rec));
}

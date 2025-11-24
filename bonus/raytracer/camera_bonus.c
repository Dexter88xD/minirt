/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:43 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/20 22:48:49 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

static void	check_plane_orientation(t_scene *scene)
{
	t_object	*temp;
	t_plane		*plane;
	t_vec3		po;

	temp = scene->objects;
	while (temp)
	{
		if (temp->type == PLANE)
		{
			plane = (t_plane *)temp->data;
			po = vec_norm(vec_sub(scene->camera.pos, plane->point));
			if (vec_dot(po, plane->normal) < 0)
				plane->normal = vec_negate(plane->normal);
		}
		temp = temp->next;
	}
}

void	init_scene(t_scene *scene, t_view *view)
{
	double	fov;

	check_plane_orientation(scene);
	fov = scene->camera.fov * (M_PI / 180.0);
	view->aspect = (double)view->width / (double)view->height;
	view->scale = tan(fov / 2.0);
	set_camera_basis(&scene->camera);
}

void	set_camera_basis(t_camera *camera)
{
	t_vec3	forward;
	t_vec3	up;
	double	check;

	forward = camera->dir;
	camera->basis.w = vec_negate(forward);
	up.x = 0;
	up.y = 1;
	up.z = 0;
	check = fabs(vec_dot(forward, up));
	if (check > GIMBAL_LOCK_THRESHOLD)
	{
		up.x = 0;
		up.y = 0;
		up.z = -1;
	}
	camera->basis.u = vec_norm(vec_cross(up, camera->basis.w));
	camera->basis.v = vec_norm(vec_cross(camera->basis.w, camera->basis.u));
}

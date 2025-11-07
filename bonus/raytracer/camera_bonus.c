/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:43 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/07 17:05:13 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minirt_bonus.h"

void	init_scene(t_scene *scene, t_view *view)
{
	double	fov;

	fov = scene->camera.fov * (M_PI / 180.0);
	view->aspect = (double)view->width / (double)view->height;
	view->scale = tan(fov / 2);
	set_camera_basis(&scene->camera);
}

void	set_camera_basis(t_camera *camera)
{
	t_vec3	forward;
	t_vec3	up;
	double	check;

	forward = vec_norm(camera->dir);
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

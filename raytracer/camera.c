/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:43 by sohamdan          #+#    #+#             */
/*   Updated: 2025/10/10 15:16:44 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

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
	t_vec3	d;
	t_vec3	up;
	double	check;

	d = vec_norm(camera->dir);
	camera->basis.w = d;
	up.x = 0;
	up.y = 1;
	up.z = 0;
	check = fabs(vec_dot(d, up));
	if (check > 0.999)
	{
		up.x = 1;
		up.y = 0;
		up.z = 0;
	}
	camera->basis.u = vec_cross(up, camera->basis.w);
	camera->basis.v = vec_cross(camera->basis.w, camera->basis.u);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rays.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:52 by sohamdan          #+#    #+#             */
/*   Updated: 2025/10/21 10:59:25 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

// Normalised Device Coordinates (NDC)
t_vec3	pixel_to_ndc(int px, int py, t_view *view)
{
	t_vec3	ndc;

	ndc.x = (2 * (px + 0.5) / view->width - 1) * view->aspect * view->scale;
	ndc.y = (1 - 2 * (py + 0.5) / view->height) * view->scale;
	ndc.z = -1;
	return (ndc);
}

t_vec3	ndc_to_camera(t_vec3 ndc, t_camera *cam)
{
	t_vec3	x;
	t_vec3	dir;
	t_vec3	u;
	t_vec3	v;
	t_vec3	w;

	u = cam->basis.u;
	v = cam->basis.v;
	w = cam->basis.w;
	x = vec_add(vec_scale(u, ndc.x), vec_scale(v, ndc.y));
	dir = vec_add(x, vec_scale(w, ndc.z));
	return (dir);
}

t_vec3	get_ray_dir(t_camera *cam, int px, int py, t_view *view)
{
	t_vec3	dir;
	t_vec3	ndc;

	ndc = pixel_to_ndc(px, py, view);
	dir = ndc_to_camera(ndc, cam);
	dir = vec_norm(dir);
	return (dir);
}

t_ray	ray_from_camera(int x, int y, t_scene *scene, t_view *view)
{
	t_ray	ray;

	ray.orig = scene->camera.pos;
	ray.dir = get_ray_dir(&scene->camera, x, y, view);
	return (ray);
}

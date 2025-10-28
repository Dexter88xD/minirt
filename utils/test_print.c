/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_print.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 19:09:38 by sohamdan          #+#    #+#             */
/*   Updated: 2025/10/28 19:20:31 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	print_color(t_color color)
{
	printf("Color(R: %.3f, G: %.3f, B: %.3f)", color.r, color.g, color.b);
}

void	print_vec3(t_vec3 vec)
{
	printf("Vec3(X: %.3f, Y: %.3f, Z: %.3f)", vec.x, vec.y, vec.z);
}

void	print_sphere(t_sphere *sphere)
{
	printf("  Sphere:\n");
	printf("    Center: ");
	print_vec3(sphere->center);
	printf("\n");
	printf("    Radius: %.3f\n", sphere->radius);
	printf("    ");
	print_color(sphere->color);
	printf("\n");
}

void	print_plane(t_plane *plane)
{
	printf("  Plane:\n");
	printf("    Point: ");
	print_vec3(plane->point);
	printf("\n");
	printf("    Normal: ");
	print_vec3(plane->normal);
	printf("\n");
	printf("    ");
	print_color(plane->color);
	printf("\n");
}

void	print_cylinder(t_cylinder *cylinder)
{
	printf("  Cylinder:\n");
	printf("    Position: ");
	print_vec3(cylinder->pos);
	printf("\n");
	printf("    Axis: ");
	print_vec3(cylinder->axis);
	printf("\n");
	printf("    Radius: %.3f\n", cylinder->radius);
	printf("    Height: %.3f\n", cylinder->height);
	printf("    ");
	print_color(cylinder->color);
	printf("\n");
}

void	print_scene_data(t_scene *scene)
{
	t_object	*current;

	printf("\n========== PARSED SCENE DATA ==========\n\n");
	printf("AMBIENT LIGHTING:\n  Ratio: %.3f\n  ", scene->ambient.ratio);
	print_color(scene->ambient.color);
	printf("\n\nCAMERA:\n  Position: ");
	print_vec3(scene->camera.pos);
	printf("\n  Direction: ");
	print_vec3(scene->camera.dir);
	printf("\n  FOV: %.3f degrees\n\nLIGHT:\n  Position: ", scene->camera.fov);
	print_vec3(scene->lights.pos);
	printf("\n  Brightness Ratio: %.3f\n  ", scene->lights.ratio);
	print_color(scene->lights.color);
	printf("\n\nOBJECTS:\n");
	current = scene->objects;
	while (current)
	{
		if (current->type == SPHERE)
			print_sphere((t_sphere *)current->data);
		else if (current->type == PLANE)
			print_plane((t_plane *)current->data);
		else if (current->type == CYLINDER)
			print_cylinder((t_cylinder *)current->data);
		current = current->next;
	}
}

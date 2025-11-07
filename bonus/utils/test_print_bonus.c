/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_print_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 19:09:38 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/07 17:14:34 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minirt_bonus.h"

void	print_color(t_color color)
{
	ft_printf("Color(R: %.3f, G: %.3f, B: %.3f)", color.r, color.g, color.b);
}

void	print_vec3(t_vec3 vec)
{
	ft_printf("Vec3(X: %.3f, Y: %.3f, Z: %.3f)", vec.x, vec.y, vec.z);
}

void	print_sphere(t_sphere *sphere)
{
	ft_printf("  Sphere:\n");
	ft_printf("    Center: ");
	print_vec3(sphere->center);
	ft_printf("\n");
	ft_printf("    Radius: %.3f\n", sphere->radius);
	ft_printf("    ");
	print_color(sphere->color);
	ft_printf("\n");
}

void	print_plane(t_plane *plane)
{
	ft_printf("  Plane:\n");
	ft_printf("    Point: ");
	print_vec3(plane->point);
	ft_printf("\n");
	ft_printf("    Normal: ");
	print_vec3(plane->normal);
	ft_printf("\n");
	ft_printf("    ");
	print_color(plane->color);
	ft_printf("\n");
}

void	print_cylinder(t_cylinder *cylinder)
{
	ft_printf("  Cylinder:\n");
	ft_printf("    Position: ");
	print_vec3(cylinder->pos);
	ft_printf("\n");
	ft_printf("    Axis: ");
	print_vec3(cylinder->axis);
	ft_printf("\n");
	ft_printf("    Radius: %.3f\n", cylinder->radius);
	ft_printf("    Height: %.3f\n", cylinder->height);
	ft_printf("    ");
	print_color(cylinder->color);
	ft_printf("\n");
}

void	print_scene_data(t_scene *scene)
{
	t_object	*current;

	ft_printf("\n========== PARSED SCENE DATA ==========\n\n");
	ft_printf("AMBIENT LIGHTING:\n  Ratio: %.3f\n  ", scene->ambient.ratio);
	print_color(scene->ambient.color);
	ft_printf("\n\nCAMERA:\n  Position: ");
	print_vec3(scene->camera.pos);
	ft_printf("\n Direction: ");
	print_vec3(scene->camera.dir);
	ft_printf("\n FOV: %.3f degrees\n\nLIGHT:\n Position: ", scene->camera.fov);
	print_vec3(scene->lights->pos);
	ft_printf("\n  Brightness Ratio: %.3f\n  ", scene->lights->ratio);
	print_color(scene->lights->color);
	ft_printf("\n\nOBJECTS:\n");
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

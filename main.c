/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:05 by sohamdan          #+#    #+#             */
/*   Updated: 2025/10/23 23:14:20 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void print_color(t_color color)
{
	printf("Color(R: %.3f, G: %.3f, B: %.3f)", color.r, color.g, color.b);
}

static void print_vec3(t_vec3 vec)
{
	printf("Vec3(X: %.3f, Y: %.3f, Z: %.3f)", vec.x, vec.y, vec.z);
}

static void print_sphere(t_sphere *sphere)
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

static void print_plane(t_plane *plane)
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

static void print_cylinder(t_cylinder *cylinder)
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

static void print_scene_data(t_scene *scene)
{
	t_object *current;

	printf("\n========== PARSED SCENE DATA ==========\n\n");
	
	printf("AMBIENT LIGHTING:\n");
	printf("  Ratio: %.3f\n", scene->ambient.ratio);
	printf("  ");
	print_color(scene->ambient.color);
	printf("\n\n");
	
	printf("CAMERA:\n");
	printf("  Position: ");
	print_vec3(scene->camera.pos);
	printf("\n");
	printf("  Direction: ");
	print_vec3(scene->camera.dir);
	printf("\n");
	printf("  FOV: %.3f degrees\n\n", scene->camera.fov);
	
	printf("LIGHT:\n");
	printf("  Position: ");
	print_vec3(scene->lights.pos);
	printf("\n");
	printf("  Brightness Ratio: %.3f\n", scene->lights.ratio);
	printf("  ");
	print_color(scene->lights.color);
	printf("\n\n");
	
	printf("OBJECTS:\n");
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
	printf("\n========================================\n\n");
}

int main(int argc, char **argv)
{
char *file_path;
    t_scene scene;
    t_view view;
    t_mlx *mlx;

    if (argc < 2)
        return (ft_printf("minirt: usage: ./minirt <scene.rt>\n"), -1);
    
    file_path = argv[1];
    
    // Check if file is valid .rt file
    if (!check_rt(file_path))
        return (ft_printf("Error: File not found or not .rt file\n"), -1);
    else
        printf("good file!\n");
    
    // Initialize scene and view
    memset(&scene, 0, sizeof(scene)); // <-- ensure fields start at 0/NULL
    view.width = WIDTH;
    view.height = HEIGHT;
	scene.objects = NULL;
	scene.ambient.ratio = 0;
	
	// Parse the scene from the .rt file
	if (parse_scene(file_path, &scene))
		return (ft_printf("Error: Failed to parse scene\n"), -1);
	else
		printf("parsing was successful!\n");
	
	// Print the parsed scene data for verification
	print_scene_data(&scene);
	
	// Initialize the scene (set up camera basis and rendering parameters)
	init_scene(&scene, &view);
	
	// Initialize MLX and render
	mlx = mlx_setup(WIDTH, HEIGHT, "MiniRT - Parser Test");
	if (!mlx)
		return (ft_printf("Failed to initialize MiniLibX\n"), -1);
	
	render_scene(&scene, mlx->img, &view);
	mlx_display(mlx);
	
	return (0);
}

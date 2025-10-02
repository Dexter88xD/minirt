#ifndef MINIRT_H
# define MINIRT_H

# include "libft.h"
# include "mlx.h"
# include <X11/keysym.h>
# include <math.h>
# include <stdio.h>
# include <unistd.h>

/****************TESTING****************/

void			test_math_utils(void);

/****************TESTING****************/

/****************************************************************/

/****************PARSING****************/

int				check_rt(char *str);

/****************STURCTCS****************/

typedef struct s_vec3
{
	double		x;
	double		y;
	double		z;
}				t_vec3;

typedef struct s_color
{
	double		r;
	double		g;
	double		b;
}				t_color;

typedef struct s_ray
{
	t_vec3		orig;
	t_vec3		dir;
}				t_ray;

typedef struct s_camera
{
	t_vec3		pos;
	t_vec3		dir;
	double		fov;
}				t_camera;

typedef struct s_light
{
	t_vec3		pos;
	double		ratio;
	t_color		color;
}				t_light;

typedef struct s_sphere
{
	t_vec3		center;
	double		radius;
	t_color		color;
}				t_sphere;

typedef struct s_plane
{
	t_vec3		point;
	t_vec3		normal;
	t_vec3		color;
}				t_plane;

typedef struct s_cylinder
{
	t_vec3		pos;
	t_vec3		axis;
	double		radius;
	double		height;
	t_color		color;
}				t_cylinder;

typedef struct s_scene
{
	t_camera	camera;
	t_light		*lights;
	void		*objects;
	t_color		ambient;
}				t_scene;

/****************MATH_LIBRARY****************/

t_vec3			vec_add(t_vec3 a, t_vec3 b);
t_vec3			vec_sub(t_vec3 a, t_vec3 b);
t_vec3			vec_scale(t_vec3 v, double s);
double			vec_dot(t_vec3 a, t_vec3 b);
t_vec3			vec_cross(t_vec3 a, t_vec3 b);
double			vec_len(t_vec3 v);
t_vec3			vec_norm(t_vec3 v);

t_color			color_add(t_color a, t_color b);
t_color			color_scale(t_color c, double s);
t_color			color_clamp(t_color c);

/****************CAMERA & RAYS****************/

#endif
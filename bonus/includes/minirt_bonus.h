/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:30 by sohamdan          #+#    #+#             */
/*   Updated: 2025/11/19 00:34:35 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_BONUS_H
# define MINIRT_BONUS_H

# include "libft.h"
# include "mlx.h"
# include <math.h>
# include <stdbool.h>
# include <stdio.h>
# include <unistd.h>

/****************MACROS****************/

# define GIMBAL_LOCK_THRESHOLD 0.999999

// # define WIDTH 1920
// # define HEIGHT 1440

# define WIDTH 1280
# define HEIGHT 960

# define KEY_ESC 65307
# define EVENT_KEY_PRESS 2
# define EVENT_DESTROY_NOTIFY 17

/****************ENUMS****************/

typedef enum e_obj_type
{
	SPHERE = 1,
	PLANE = 2,
	CYLINDER = 3
}					t_obj_type;

/****************STURCTS****************/

typedef struct s_num
{
	int	i;
	int	j;
}	t_num;

// coefficients and discriminant for sphere/cylinder intersection.
typedef struct s_quad
{
	double			a;
	double			b;
	double			c;
	double			delta;
}					t_quad;

typedef struct s_vec3
{
	double			x;
	double			y;
	double			z;
}					t_vec3;

typedef struct s_color
{
	double			r;
	double			g;
	double			b;
}					t_color;

typedef struct s_ray
{
	t_vec3			orig;
	t_vec3			dir;
}					t_ray;

typedef struct s_basis
{
	t_vec3			u;
	t_vec3			v;
	t_vec3			w;
}					t_basis;

typedef struct s_camera
{
	t_vec3			pos;
	t_vec3			dir;
	double			fov;
	t_basis			basis;
}					t_camera;

typedef struct s_hit
{
	double			t;
	t_vec3			point;
	t_vec3			normal;
	t_color			color;
	double			k_s;
	double			shininess;
	int				type;
}					t_hit;

typedef struct s_view
{
	int				width;
	int				height;
	double			aspect;
	double			scale;
}					t_view;

typedef struct s_ambiant
{
	double			ratio;
	t_color			color;
}					t_ambiant;

typedef struct s_light
{
	t_vec3			pos;
	double			ratio;
	t_color			color;
	struct s_light	*next;

}					t_light;

typedef struct s_sphere
{
	t_vec3			center;
	double			radius;
	t_color			color;
	double			k_s;
	double			shininess;
}					t_sphere;

typedef struct s_plane
{
	t_vec3			point;
	t_vec3			normal;
	t_color			color;
	double			k_s;
	double			shininess;
}					t_plane;

typedef struct s_cylinder
{
	t_vec3			pos;
	t_vec3			axis;
	double			radius;
	double			height;
	t_color			color;
	double			k_s;
	double			shininess;
}					t_cylinder;

typedef struct s_object
{
	t_obj_type		type;
	void			*data;
	struct s_object	*next;
}					t_object;

typedef struct s_gc
{
	void			*ptr;
	struct s_gc		*next;
}					t_gc;

typedef struct s_gc_node
{
	t_gc			*head;
}					t_gc_node;

typedef struct s_scene
{
	t_camera		camera;
	t_light			*lights;
	t_object		*objects;
	t_ambiant		ambient;
	t_gc_node		*gc;
}					t_scene;

typedef struct s_img
{
	void			*ptr;
	char			*addr;
	int				bpp;
	int				l_len;
	int				endn;
}					t_img;

typedef struct s_mlx
{
	void			*mlx;
	void			*win;
	t_img			*img;
	t_gc_node		*gc;
}					t_mlx;

// coefficients for caps and cylinder calculations
typedef struct s_caps_info
{
	double			denom;
	t_vec3			c1;
	t_vec3			c2;
	t_vec3			po;
	double			d1;
	double			d2;
}					t_caps;

typedef struct s_hit_info
{
	double			t[4];
	t_vec3			p[4];
	t_vec3			n[4];
	bool			valid[4];
}					t_info;

/****************PRINT TEST****************/

void				print_color(t_color color);
void				print_vec3(t_vec3 vec);
void				print_sphere(t_sphere *sphere);
void				print_plane(t_plane *plane);
void				print_cylinder(t_cylinder *cylinder);
void				print_scene_data(t_scene *scene);

/****************PARSING****************/

int					check_rt(char *str);
int					ft_num_tokens(char **token);
int					is_valid_num(char *str);
int					parse_scene(char *file, t_scene *scene);

t_color				parse_color(char *str, t_scene *scene);

t_vec3				parse_vec3(char *str, t_scene *scene);

void				validate_color(char **s, t_color *color, t_scene *scene);
void				handle_id(char **tokens, t_scene *scene);
void				process_line(char *line);
void				parse_line(char *line, t_scene *scene);
void				parse_ambient(char **tokens, t_scene *scene);
void				parse_camera(char **tokens, t_scene *scene);
void				parse_light(char **tokens, t_scene *scene);
void				parse_sphere(char **tokens, t_scene *scene);
void				parse_plane(char **tokens, t_scene *scene);
t_plane				*init_plane(char **tokens, t_scene *scene);
void				parse_cylinder(char **tokens, t_scene *scene);

void				check_range(t_vec3 vec,t_scene *scene);

/****************MATH_LIBRARY****************/

t_vec3				vec_add(t_vec3 a, t_vec3 b);
t_vec3				vec_sub(t_vec3 a, t_vec3 b);
t_vec3				vec_mul(t_vec3 a, t_vec3 b);
t_vec3				vec_scale(t_vec3 v, double s);
double				vec_dot(t_vec3 a, t_vec3 b);
t_vec3				vec_cross(t_vec3 a, t_vec3 b);
double				vec_len(t_vec3 v);
t_vec3				vec_norm(t_vec3 v);
t_vec3				vec_negate(t_vec3 v);

t_color				color_add(t_color a, t_color b);
t_color				color_mul(t_color a, t_color b);
t_color				color_scale(t_color c, double s);
t_color				color_clamp(t_color c);

int					color_to_int(t_color c);
double				ft_atof(char *s);

/****************CAMERA & RAYS****************/

void				init_scene(t_scene *scene, t_view *view);
void				set_camera_basis(t_camera *camera);

t_ray				ray_from_camera(int x, int y, t_scene *scene, t_view *view);

t_vec3				pixel_to_ndc(int px, int py, t_view *view);
t_vec3				ndc_to_camera(t_vec3 ndc, t_camera *cam);
t_vec3				get_ray_dir(t_camera *cam, int px, int py, t_view *view);

/****************INTERSECTIONS****************/

bool				hit_sphere(t_ray ray, t_sphere *s, t_hit *rec);
bool				hit_plane(t_ray ray, t_plane *p, t_hit *rec);

int					valid_points(t_info *info);
void				initialise_info(t_quad *q, t_info *info);
void				valid_height(t_cylinder *c, t_info *f, int i, double y);
void				caps_helper(t_ray ray, t_cylinder *c, t_info *f, t_caps *p);
bool				hit_cylinder(t_ray ray, t_cylinder *c, t_hit *rec);

bool				hit_object(t_ray ray, t_object *obj, t_hit *rec);
bool				hit_scene(t_ray ray, t_scene *scene, t_hit *rec);

/****************LIGHTING****************/

void				shade(t_scene *sc, t_hit *rec);
bool				shadowed(t_scene *sc, t_light *temp, t_hit *rec, t_vec3 l);
bool				parse_specular(char *k_s_token, char *shininess_token,
						double *k_s, double *shininess);

/****************RENDERING****************/

void				render_scene(t_scene *scene, t_img *img, t_view *view);
void				put_pixel(t_img *img, int x, int y, t_color color);
void				my_mlx_pixel_put(t_img *data, int x, int y, int color);

/****************INITIALISATION AND WINDOW MANAGEMENT****************/

t_mlx				*mlx_setup(t_gc_node *gc, int width, int height,
						const char *title);
void				mlx_display(t_mlx *mlx);

/****************CLEAN-UP & ERRORS****************/

void				gc_init(t_gc_node *gc);
void				*ft_malloc(t_gc_node *gc, size_t size);
void				ft_free(t_gc_node *gc, void *ptr);
void				ft_free_all(t_gc_node *gc);
void				ft_error(t_scene *sc, char *msg);
char				**ft_split_gc(t_scene *scene, char const *s, char c);
char				*ft_strtrim_gc(t_scene *scene, char const *s1, char const *set);

#endif
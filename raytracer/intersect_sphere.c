#include "minirt.h"

bool	hit_sphere(t_ray ray, t_sphere *sphere, t_hit *rec)
{
	t_vec3	oc;
	double	a;
	double	b;
	double	c;
	double	delta;
	double	t1;
	double	t2;

	oc = vec_sub(ray.orig, sphere->center);
	a = vec_dot(ray.dir, ray.dir);
	b = 2 * vec_dot(ray.dir, oc);
	c = vec_dot(oc, oc) - (sphere->radius * sphere->radius);
	delta = (b * b) - 4 * a * c;
	if (delta < 0)
		return (false);
	t1 = (-b - sqrt(delta)) / (2 * a);
	t2 = (-b + sqrt(delta)) / (2 * a);
	if (t1 < 0 && t2 < 0)
		return (false);
	else if (t1 - t2 < 0)
	{
		rec->t = t2;
		rec->point = vec_add(ray.orig, vec_scale(ray.dir, t2));
		rec->normal = vec_norm(vec_sub(rec->point, sphere->center));
		rec->color = sphere->color;
		rec->type = SPHERE;
	}
	else
	{
		rec->t = t1;
		rec->point = vec_add(ray.orig, vec_scale(ray.dir, t1));
		rec->normal = vec_norm(vec_sub(rec->point, sphere->center));
		rec->color = sphere->color;
		rec->type = SPHERE;
	}
	return (true);
}

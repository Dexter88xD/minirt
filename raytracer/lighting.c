#include "minirt.h"

t_color	shade(t_scene *sc, t_hit *rec)
{
	t_color	ambient;
	t_color	diffuse;
	t_color	result;
	t_vec3	l;
	double	lambert;

	ambient = color_mul(sc->ambient.color, rec->color);
	ambient = color_scale(ambient, sc->ambient.ratio);
	l = vec_norm(vec_sub(sc->lights.pos, rec->point));
	lambert = fmax(0.0, vec_dot(rec->normal, l));
	diffuse = color_mul(sc->lights.color, rec->color);
	diffuse = color_scale(diffuse, lambert);
	diffuse = color_scale(diffuse, sc->lights.ratio);
	result = color_add(ambient, diffuse);
	return (result);
}

bool	shadowed(t_scene *sc, t_vec3 p, t_light *l)
{
	(void)sc, (void)p, (void)l;
	return (true);
}

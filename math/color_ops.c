#include "minirt.h"

t_color	color_add(t_color a, t_color b)
{
	t_color	result;

	result.r = a.r + b.r;
	result.g = a.g + b.g;
	result.b = a.b + b.b;
	return (result);
}

t_color	color_scale(t_color c, double s)
{
	t_color	result;

	result.r = c.r * s;
	result.g = c.g * s;
	result.b = c.b * s;
	return (result);
}

t_color	color_clamp(t_color c)
{
	t_color	result;

	result.r = fmax(0.0, fmin(1.0, c.r));
	result.g = fmax(0.0, fmin(1.0, c.g));
	result.b = fmax(0.0, fmin(1.0, c.b));
	return (result);
}

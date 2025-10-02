#include "minirt.h"

// It is also called magnitude
double	vec_len(t_vec3 v)
{
	double	result;

	result = sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
	return (result);
}

// Check notion for the reason of using 1e-6
t_vec3	vec_norm(t_vec3 v)
{
	t_vec3	result;
	double	magnitude;

	magnitude = vec_len(v);
	if (magnitude <= 1e-6)
	{
		result.x = 0;
		result.y = 0;
		result.z = 0;
		return (result);
	}
	result.x = v.x / magnitude;
	result.y = v.y / magnitude;
	result.z = v.z / magnitude;
	return (result);
}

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

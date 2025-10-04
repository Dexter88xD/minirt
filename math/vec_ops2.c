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

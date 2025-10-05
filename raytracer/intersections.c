#include "minirt.h"

bool	hit_object(t_ray ray, t_object *obj, t_hit *rec)
{
	t_hit	temp;
	bool	hit;
	double	closest;

	closest = INFINITY;
	hit = false;
	while (obj)
	{
		if (obj->type == SPHERE && hit_sphere(ray, obj->data, &temp))
		{
			if (temp.t < closest)
			{
				closest = temp.t;
				*rec = temp;
				hit = true;
			}
		}
		else if (obj->type == PLANE)
			printf("Coming Soon\n");
		else if (obj->type == CYLINDER)
			printf("Coming Soon\n");
		obj = obj->next;
	}
	return (hit);
}

bool	hit_scene(t_ray ray, t_scene *scene, t_hit *rec)
{
	return (hit_object(ray, scene->objects, rec));
}

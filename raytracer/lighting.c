/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lighting.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:16:10 by sohamdan          #+#    #+#             */
/*   Updated: 2025/10/21 10:54:06 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	shade(t_scene *sc, t_hit *rec)
{
	t_vec3	l;
	t_color	ambient;
	t_color	diffuse;
	double	lambert;

	ambient = color_mul(sc->ambient.color, rec->color);
	ambient = color_scale(ambient, sc->ambient.ratio);
	
	l = vec_norm(vec_sub(sc->lights.pos, rec->point)); // vector between point of contact and light source
	lambert = fmax(0.0, vec_dot(rec->normal, l));	// lambert cosine law
	diffuse = color_mul(sc->lights.color, rec->color);	// multiplication of light's color and the object color
	diffuse = color_scale(diffuse, lambert);
	diffuse = color_scale(diffuse, sc->lights.ratio);
	
	// rec->color = ambient;
	rec->color = color_add(ambient, diffuse);
}

bool	shadowed(t_scene *sc, t_vec3 p, t_light *l)
{
	(void)sc, (void)p, (void)l;
	return (true);
}

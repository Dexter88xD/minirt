/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 15:17:44 by mbouyi            #+#    #+#             */
/*   Updated: 2025/10/27 15:55:46 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec3 vector_add(t_vec3 a, t_vec3 b)
{
    t_vec3 res;

    res.x = a.x + b.x;
    res.y = a.y + b.y;
    res.z = a.z + b.z;
    return(res);
}
t_vec3 vector_sub(t_vec3 a, t_vec3 b)
{
    t_vec3 res;

    res.x = a.x - b.x;
    res.y = a.y - b.y;
    res.z = a.z - b.z;
    return(res);
}
t_vec3 vector_mult(t_vec3 a,t_vec3 b)
{
    t_vec3 res;

    res.x = a.x * b.x;
    res.y = a.y * b.y;
    res.z = a.z * b.z;
    return(res);
}
t_vec3  vector_sca(t_vec3 a, double k)
{
    t_vec3 res;

    res.x = a.x * k;
    res.y = a.y * k;
    res.z = a.z *k;
    return(res);
}
t_vec3 vector_dot(t_vec3 a, t_vec3 b)
{
    t_vec3 res;

    res = (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
    return(res);
}
t_vec3 vector_cross(t_vec3 a,t_vec3 b)
{
    t_vec3 res;

    res.x = (a.y * b.z) - (a.z * b.y);
    res.y = (a.z * b.x) - (a.x * b.z);
    res.z = (a.x * b.y) - (a.y * b.x);
    return (res);
}
t_vec3 vector_magnitude(t_vec3 a)
{
    int res;

    res = sqrt((a.x * a.x) + (a.y * a.y) + (a.z * a.z));
    return(res);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atof.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohamdan <sohamdan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 17:29:43 by mbouyi            #+#    #+#             */
/*   Updated: 2025/10/23 22:25:58 by sohamdan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
static double fract_part(char *s,int i)
{
    double r;
    double x;

    r = 0;
    x = 0.1;
    while(ft_isdigit(s[i]))
    {
        r = r + (s[i] - '0') * x;
        i++;
        x *= 0.1;
    }
    return(r);
}
double ft_atof(char *s)
{
    int i;
    int sign;
    double r;

    i = 0;
    sign = 1;
    r = 0;
    while(s[i] == ' ' || s[i] == '\t')
        i++;
    if(s[i] == '-')
    {
        sign = -1;
        i++;
    }
    else if(s[i] == '+')
        i++;
    while(ft_isdigit(s[i]))
    {
        r = r * 10 + s[i] - '0';
        i++;
    }
    if(s[i] == '.')
        i++;
    return((r + fract_part(s,i)) * sign);
}
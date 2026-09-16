/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   math_1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 11:50:17 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/15 17:43:33 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec3	vec_cross(t_vec3 v1, t_vec3 v2)
{
	t_vec3	result;

	result.x = v1.y * v2.z - v1.z * v2.y;
	result.y = v1.z * v2.x - v1.x * v2.z;
	result.z = v1.x * v2.y - v1.y * v2.x;
	return (result);
}

/*
t_vec3	vec_normalize(t_vec3 src)
{
	double	magnitude;

	magnitude = vec_magnitude(src);
	if (magnitude == 0)
		return (src);
	src.x /= magnitude;
	src.y /= magnitude;
	src.z /= magnitude;
	return (src);
}
	*/

t_vec3	vec_normalize(t_vec3 src)
{
	double	len_sq;
	double	inv_len;

	len_sq = vec_dot(src, src);
	inv_len = 1.0 / sqrt(len_sq);
	inv_len *= len_sq != 0;
	return (vec_scalar(src, inv_len));
}

double	distance(t_point3 *a, t_point3 *b)
{
	return (sqrt(square(a->x - b->x) + square(a->y - b->y) + square(a->z
				- b->z)));
}

double	square(double x)
{
	return (x * x);
}

bool	is_parallel_dot(t_vec3 v1, t_vec3 v2)
{
	return (fabs(vec_dot(v1, v2)) > 1 - EPSILON);
}

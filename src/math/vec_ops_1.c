/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_ops_1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 11:50:17 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/21 17:36:46 by mhamedin         ###   ########.fr       */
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

t_point3	ray_at(t_ray *r, double d)
{
	return (vec_add(r->origin, vec_scalar(r->direction, d)));
}

bool	is_parallel_cross(t_vec3 v1, t_vec3 v2)
{
	t_vec3	cross;
	double	v1_sq;
	double	v2_sq;
	double	cross_sq;

	cross = vec_cross(v1, v2);
	v1_sq = pow(v1.x, 2) + pow(v1.y, 2) + pow(v1.z, 2);
	v2_sq = pow(v2.x, 2) + pow(v2.y, 2) + pow(v2.z, 2);
	cross_sq = pow(cross.x, 2) + pow(cross.y, 2) + pow(cross.z, 2);
	return (cross_sq < EPILSON * v1_sq * v2_sq);
}

bool	is_parallel_dot(t_vec3 v1, t_vec3 v2)
{
	return (fabs(vec_dot(v1, v2)) > 1 - EPILSON);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersections.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 16:16:41 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/28 21:00:29 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "render.h"

bool	sp_get_intersection(const t_sphere *sp, const t_ray *ray,
			t_point3 *hit_point)
{
	t_quad	quad;
	t_vec3	oc; // Origin to Center
	double	discriminant;
	double	solution;

	oc = vec_sub(ray->origin, sp->center);
	quad.a = vec_dot(ray->direction, ray->direction);
	quad.b = 2 * vec_dot(ray->direction, oc);
	quad.c = vec_dot(oc, oc) - square(sp->radius);
	if (!solve_quadratic(quad, &discriminant))
		return (false);
	if (!set_closest_solution(quad.t1, quad.t2, &solution))
		return (false);
	*hit_point = ray_at(ray, solution);
	return (true);
}


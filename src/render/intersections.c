/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersections.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 16:16:41 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/31 16:15:04 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minirt.h"
#include "render.h"

bool	sp_get_intersection(const t_sphere *sp, t_ray *ray,
			t_point3 *hit_point)
{
	t_quad	quad;
	t_vec3	oc; // Origin to Center
	double	solution;

	oc = vec_sub(ray->origin, sp->center);
	quad.a = vec_dot(ray->direction, ray->direction);
	quad.b = 2.0 * vec_dot(ray->direction, oc);
	quad.c = vec_dot(oc, oc) - square(sp->radius);
	if (!solve_quadratic(&quad))
		return (false);
	if (!set_closest_solution(quad.t1, quad.t2, &solution))
		return (false);
	*hit_point = ray_at(ray, solution);
	return (true);
}

bool	pl_get_intersection(const t_plane *pl, t_ray *ray,
			t_point3 *hit_point)
{
	double	denom;
	double	t;

	denom = vec_dot(ray->direction, pl->normal);
	if (fabs(denom) < EPSILON)
		return (false);
	t = (vec_dot(vec_sub(pl->center, ray->origin), pl->normal)) / denom;
	if (t < EPSILON)
		return (false);
	*hit_point = ray_at(ray, t);
	return (true);
}

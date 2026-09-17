/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersections.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 16:16:41 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/17 17:15:33 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

bool	sp_get_intersection(const t_sphere *sp, t_ray *ray, double *t)
{
	t_quad	quad;
	double	solution;
	t_vec3	oc;

	oc = vec_sub(ray->origin, sp->center);
	// this vec_dot(ray->direction, ray->direction) == 1
	quad.a = 1.0;
	quad.b = 2.0 * vec_dot(ray->direction, oc);
	quad.c = vec_dot(oc, oc) - square((double)sp->radius);
	if (!solve_quadratic(&quad))
		return (false);
	if (!set_closest_solution(quad.t1, quad.t2, &solution))
		return (false);
	*t = solution;
	return (true);
}

bool	pl_get_intersection(const t_plane *pl, t_ray *ray, double *t)
{
	double	denom;
	double	solution;

	denom = vec_dot(ray->direction, pl->normal);
	if (fabs(denom) < EPS_LOW)
		return (false);
	solution = (vec_dot(vec_sub(pl->center, ray->origin), pl->normal)) / denom;
	if (solution < EPS_LOW)
		return (false);
	*t = solution;
	return (true);
}

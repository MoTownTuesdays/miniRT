/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersections.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 16:16:41 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/26 16:07:34 by mhamedin         ###   ########.fr       */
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

	oc = vec_subtract(ray->origin, sp->center);
	quad.a = vec_dot(ray->direction, ray->direction);
	quad.b = 2 * vec_dot(ray->direction, oc);
	quad.c = vec_dot(oc, oc) - square(sp->radius);
	discriminant = square(quad.b) - 4 * quad.a * quad.c;
	if (discriminant < 0)
		return (false);
	quad.t1 = (-(quad.b) + sqrt(discriminant)) / (2 * quad.a);
	quad.t2 = (-(quad.b) - sqrt(discriminant)) / (2 * quad.a);
	if (quad.t1 > 0.0)
		solution = quad.t1;
	else if (quad.t2 > 0.0)
		solution = quad.t2;
	else
		return (false);
	*hit_point = vec_add(ray->origin, vec_dot(ray->direction, solution));
	return (true);
}

bool	cy_get_intersection(const t_cylinder *cy, const t_ray *ray,
			t_point3 *hit_point)
{
	t_quad	quad;
	t_vec3	oc;
	double	discriminant;
	double	solution;

	oc = vec_subtract(ray->origin, cy->center);
	quad.a = vec_dot(ray->direction, ray->direction)
		- square(vec_dot(ray->direction, cy->normal));
	quad.b = 2 * (vec_dot(ray->direction, oc)
			- vec_dot(ray->direction, cy->normal) * vec_dot(oc, cy->normal));
	quad.c = vec_dot(oc, oc)
		- square(vec_dot(oc, cy->normal)) - square(cy->radius);
	discriminant = square(quad.b) - 4 * quad.a * quad.c;
	if (discriminant < 0)
		return (false);
	if (!check_cy_solution(cy, &quad, solution))
		return (false);
	*hit_point = vec_add(ray->origin, vec_dot(ray->direction, solution));
	return (true);
}

static bool	check_cy_solution(const t_cylinder *cy, t_quad *quad, double solution)
{
	quad->t1 = (-(quad->b) + sqrt(discriminant)) / (2 * quad->a);
	quad->t2 = (-(quad->b) - sqrt(discriminant)) / (2 * quad->a);
	if (quad->t1 > 0.0)
		solution = quad->t1;
	else if (quad->t2 > 0.0)
		solution = quad->t2;
	else
		return (false);
	
}

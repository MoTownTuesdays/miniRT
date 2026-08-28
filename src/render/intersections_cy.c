/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersections_cy.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/28 12:59:54 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/28 21:05:14 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "render.h"

static bool	is_solution_in_cy(const t_cylinder *cy, double t, t_ray *ray);
static void	cy_set_cap_plane(
				t_cylinder *cy,
				t_plane *lower_pl,
				t_plane *upper_pl);

bool	cy_get_intersection(const t_cylinder *cy, const t_ray *ray,
			t_point3 *hit_point)
{
	t_quad	quad;
	t_vec3	oc;
	double	discriminant;
	double	solution;

	oc = vec_sub(ray->origin, cy->center);
	quad.a = vec_dot(ray->direction, ray->direction)
		- square(vec_dot(ray->direction, cy->normal));
	quad.b = 2 * (vec_dot(ray->direction, oc)
			- vec_dot(ray->direction, cy->normal) * vec_dot(oc, cy->normal));
	quad.c = vec_dot(oc, oc)
		- square(vec_dot(oc, cy->normal)) - square(cy->radius);
	if (!solve_quadratic(quad, &discriminant))
		return (false);
	if (!is_solution_in_cy(cy, t1, ray) && !is_solution_in_cy(cy, t2, ray))
		return (false);
	if (!set_closest_solution(quad.t1, quad.t2, &solution))
		return (false);
	*hit_point = ray_at(ray, solution);
	return (true);
}

static bool	is_solution_in_cy(const t_cylinder *cy, double t, t_ray *ray)
{
	t_point3	ray_at_t;
	t_vec3		ray_minus_center;
	double		distance_from_center;
	t_plane		lower_cap;
	t_plane		upper_cap;

	cy_set_cap_plane(cy, &lower_cy_pl, &upper_cy_pl);
	ray_at_t = ray_at(ray, t);
	ray_minus_center = vec_sub(ray_at_t, cy->center);
	distance_from_center = vec_dot(ray_minus_center, cy->normal);
	if (fabs(distance_from_center) <= (cy->height) / 2)
	{
		if (fabs(distance_from_center) == (cy->height) / 2)
		{
			if (!pl_get_intersection(&lower_cap, ray, ray_at_t)
					&& !pl_get_intersection(&upper_cap, ray, ray_at_t))
					return (false)
		}
		return (true);
	}
	return (false);
}

static void	cy_set_cap_plane(
				t_cylinder *cy,
				t_plane *lower_pl,
				t_plane *upper_pl)
{
	lower_pl->center =
		vec_sub((t_vec3)cy->center, vec_scalar(cy->normal, cy->height / 2));
	upper_pl->center =
		vec_add((t_vec3)cy->center, vec_scalar(cy->normal, cy->height / 2));
	lower_pl->normal = cy->normal;
	upper_pl->normal = cy->normal;
	lower_pl->rgb = cy->rgb;
	upper_pl->rgb = cy->rgb;
}

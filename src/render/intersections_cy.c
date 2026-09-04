/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersections_cy.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/28 12:59:54 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/04 14:47:31 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "render.h"

static bool	are_solutions_in_cy(const t_cylinder *cy, const t_ray *ray,
				const t_quad *quad,double *solution);
static bool	is_solution_in_cap(const t_cylinder *cy, const t_ray *ray,
				const t_plane *cy_cap, double *solution);
static void	cy_set_cap_plane( const t_cylinder *cy, t_plane *cy_cap, t_vec3 h);
static bool	is_solution_in_cy(const t_cylinder *cy,
				double t, const t_ray *ray);

bool	cy_get_intersection(const t_cylinder *cy, const t_ray *ray,
			t_point3 *hit_point)
{
	t_quad		quad;
	t_vec3		oc;
	t_plane		cy_cap;
	double		solution;
	double		cap_solution;

	solution = -1.0;
	cy_set_quadratic_values(cy, ray, &oc, &quad);
	if (solve_quadratic(&quad, &quad.discriminant))
		are_solutions_in_cy(cy, ray, &quad, &solution);
	cy_set_cap_plane(cy, &cy_cap, vec_scale(cy->normal, cy->height / 2.0)); // upper cy cap
	if (is_solution_in_cap(cy, ray, &cy_cap, &cap_solution)
		&& (solution < 0.0 || cap_solution < solution))
		solution = cap_solution;
	cy_set_cap_plane(cy, &cy_cap, vec_scale(cy->normal, -(cy->height / 2.0))); // lower cy cap
	if (is_solution_in_cap(cy, ray, &cy_cap, &cap_solution)
		&& (solution < 0.0 || cap_solution < solution))
		solution = cap_solution;
	if (solution < 0.0)
		return (false);
	*hit_point = ray_at(ray, solution);
	return (true);
}

static bool	are_solutions_in_cy(const t_cylinder *cy, const t_ray *ray,
				t_quad *quad, double *solution)
{
	if (!is_solution_in_cy(cy, quad->t1, ray))
		quad->t1 = -1.0;
	if (!is_solution_in_cy(cy, quad->t2, ray))
		quad->t2 = -1.0;
	return (set_closest_solution(quad->t1, quad->t2, solution));
}

static void	cy_set_cap_plane(const t_cylinder *cy, t_plane *cy_cap, t_vec3 h)
{
	cy_cap->center = vec_add((t_vec3)cy->center, h);
	cy_cap->normal = cy->normal;
	cy_cap->rgb = cy->rgb;
}

static bool	is_solution_in_cap(const t_cylinder *cy, const t_ray *ray,
				const t_plane *cy_cap, double *solution)
{
	t_point3	hit;
	t_vec3		diff;
	double		t;

	if (!pl_get_intersection(cy_cap, ray, &hit))
		return (false);
	diff = vec_sub(hit, cy_cap->center);
	if (vec_dot(diff, diff) > square(cy->radius))
		return (false);
	t = point_distance(ray->origin, hit);
	if (t <= EPSILON)
		return (false);
	*solution = t;
	return (true);
}

static bool	is_solution_in_cy(const t_cylinder *cy,
				double t, const t_ray *ray)
{
	t_point3	p;
	t_vec3		pc;
	double		d;

	if (t < 0.0)
		return (false);
	p = ray_at(ray, t);
	pc = vec_sub(p, cy->center);
	d = vec_dot(pc, cy->normal);
	return (fabs(d) <= cy->height / 2.0);
}

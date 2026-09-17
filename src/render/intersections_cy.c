/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersections_cy.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/28 12:59:54 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/17 17:15:33 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

// we can optimize this here much more by keeping the oc, d_dot_n and oc_dot_n

static void    cy_set_quadratic_values(const t_cylinder *cy, const t_ray *ray,
                t_vec3 *oc, t_quad *quad);
static bool    check_walls(const t_cylinder *cy, t_quad *quad,
                double *solution);
static void    cy_set_cap_plane(const t_cylinder *cy, t_plane *cy_cap, t_vec3 h);
static bool    is_solution_in_cap(const t_cylinder *cy, t_ray *ray,
                const t_plane *cy_cap, double *solution);

bool    cy_get_intersection(const t_cylinder *cy, t_ray *ray,
            double *t)
{
	t_quad    quad;
	t_vec3    oc;
	t_plane    cy_cap;
	double    solution;
	double    cap_solution;

	solution = -1.0;
	cy_set_quadratic_values(cy, ray, &oc, &quad);
	if (solve_quadratic(&quad))
		check_walls(cy, &quad, &solution);
	cy_set_cap_plane(cy, &cy_cap, vec_scalar(cy->normal, (double)cy->height / 2.0));
	if (is_solution_in_cap(cy, ray, &cy_cap, &cap_solution)
		&& (solution < EPS_LOW || cap_solution < solution))
	solution = cap_solution;
	cy_set_cap_plane(cy, &cy_cap, vec_scalar(cy->normal, -(cy->height / 2.0)));
	if (is_solution_in_cap(cy, ray, &cy_cap, &cap_solution)
		&& (solution < EPS_LOW || cap_solution < solution))
		solution = cap_solution;
	if (solution < EPS_LOW)
		return (false);
	*t = solution;
	return (true);
}

static void    cy_set_quadratic_values(const t_cylinder *cy, const t_ray *ray,
        t_vec3 *oc, t_quad *quad)
{
    // vec_dot(ray->direction, ray->direction) == 1 since it was normalized
    *oc = vec_sub(ray->origin, cy->center);
    quad->d_dot_n = vec_dot(ray->direction, cy->normal);;
    quad->oc_dot_n = vec_dot(*oc, cy->normal);
    quad->a = 1.0 - square(quad->d_dot_n);
    quad->b = 2.0 * (vec_dot(ray->direction, *oc)
             - quad->d_dot_n * quad->oc_dot_n);
    quad->c = vec_dot(*oc, *oc) - square(quad->oc_dot_n) - square(cy->radius);
}

static bool    check_walls(const t_cylinder *cy, t_quad *quad, double *solution)
{
    double    axis_distance;

    axis_distance = quad->oc_dot_n + quad->t1 * quad->d_dot_n;
    if (quad->t1 < EPS_LOW || fabs(axis_distance) > cy->height / 2.0)
        quad->t1 = -1.0;
    axis_distance = quad->oc_dot_n + quad->t2 * quad->d_dot_n;
    if (quad->t2 < EPS_LOW || fabs(axis_distance) > cy->height / 2.0)
        quad->t2 = -1.0;
    return (set_closest_solution(quad->t1, quad->t2, solution));
}

static void    cy_set_cap_plane(const t_cylinder *cy, t_plane *cy_cap, t_vec3 h)
{
    cy_cap->center = vec_add((t_vec3)cy->center, h);
    cy_cap->normal = cy->normal;
    cy_cap->rgb = cy->rgb;
}

static bool    is_solution_in_cap(const t_cylinder *cy, t_ray *ray,
        const t_plane *cy_cap, double *solution)
{
    t_point3    hit;
    t_vec3        diff;
    double        t;

    if (!pl_get_intersection(cy_cap, ray, &t))
        return (false);
    hit = ray_at(ray, t);
    diff = vec_sub(hit, cy_cap->center);
    if (vec_dot(diff, diff) > square(cy->radius))
        return (false);
    *solution = t;
    return (true);
}

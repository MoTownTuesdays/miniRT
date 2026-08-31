/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/28 19:44:59 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/31 16:15:24 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "render.h"

bool	set_closest_solution(double t1, double t2, double *solution)
{
	bool	t1_valid;
	bool	t2_valid;

	t1_valid = (t1 > EPSILON);
	t2_valid = (t2 > EPSILON);
	if (t1_valid && t2_valid)
	{
		if (t1 < t2)
			*solution = t1;
		else
			*solution = t2;
	}
	else if (t1_valid)
		*solution = t1;
	else if (t2_valid)
		*solution = t2;
	else
		return (false);
	return (true);
}

bool	solve_quadratic(t_quad *quad)
{
	quad->discriminant = square(quad->b) - 4.0 * quad->a * quad->c;
	if (quad->discriminant < EPSILON)
		return (false);
	quad->t1 = (-(quad->b) + sqrt(quad->discriminant)) / (2.0 * quad->a);
	quad->t2 = (-(quad->b) - sqrt(quad->discriminant)) / (2.0 * quad->a);
	return (true);
}

void	cy_set_quadratic_values(const t_cylinder *cy, const t_ray *ray,
				t_vec3 *oc, t_quad *quad)
{
	*oc = vec_sub(ray->origin, cy->center);
	quad->a = vec_dot(ray->direction, ray->direction)
		- square(vec_dot(ray->direction, cy->normal));
	quad->b = 2.0 * (vec_dot(ray->direction, oc)
			- vec_dot(ray->direction, cy->normal) * vec_dot(oc, cy->normal));
	quad->c = vec_dot(oc, oc)
		- square(vec_dot(oc, cy->normal)) - square(cy->radius);
}


/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/28 19:44:59 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/15 16:47:47 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
	double	sqrt_discriminant;
	double	denominator;

	quad->discriminant = square(quad->b) - 4.0 * quad->a * quad->c;
	if (quad->discriminant < EPSILON)
		return (false);
	sqrt_discriminant = sqrt(quad->discriminant);
	denominator = 2.0 * quad->a;
	quad->t1 = (-(quad->b) + sqrt_discriminant) / denominator;
	quad->t2 = (-(quad->b) - sqrt_discriminant) / denominator;
	return (true);
}

void	cy_set_quadratic_values(const t_cylinder *cy, const t_ray *ray,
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

t_point3	get_pixel_point(t_camera *camera, t_viewport *vp, int x, int y)
{
	t_point3	point;
	double		x_offset;
	double		y_offset;

	x_offset = (x + 0.5) * vp->pxl_width;
	y_offset = (y + 0.5) * vp->pxl_height;
	point = vp->top_left;
	point = vec_add(point, vec_scalar(camera->right, x_offset));
	point = vec_add(point, vec_scalar(camera->up, -y_offset));
	return (point);
}


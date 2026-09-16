/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/28 19:44:59 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/16 19:46:29 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

bool	set_closest_solution(float t1, float t2, float *solution)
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
	float	sqrtf_discriminant;
	float	denominator;

	if (quad->a == 0)
		return (false);
	quad->discriminant = square(quad->b) - 4.0 * quad->a * quad->c;
	if (quad->discriminant < EPSILON)
		return (false);
	sqrtf_discriminant = sqrtf(quad->discriminant);
	denominator = 2.0 * quad->a;
	quad->t1 = (-(quad->b) + sqrtf_discriminant) / denominator;
	quad->t2 = (-(quad->b) - sqrtf_discriminant) / denominator;
	return (true);
}

t_point3	get_pixel_point(t_camera *camera, t_viewport *vp, int x, int y)
{
	t_point3	point;
	float		x_offset;
	float		y_offset;

	x_offset = (x + 0.5) * vp->pxl_width;
	y_offset = (y + 0.5) * vp->pxl_height;
	point = vp->top_left;
	point = vec_add(point, vec_scalar(camera->right, x_offset));
	point = vec_add(point, vec_scalar(camera->up, -y_offset));
	return (point);
}

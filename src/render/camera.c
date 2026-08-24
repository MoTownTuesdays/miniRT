/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 18:01:01 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/24 17:04:21 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	init_camera(t_camera *camera)
{
	t_vec3	world_up;

	camera->forward = vec_normalize(camera->orientation);
	world_up = (t_vec3){0, 1, 0};
	if (is_parallel_dot(camera->forward, world_up))
	{
		world_up = (t_vec3){1, 0 ,0};
		if (is_parallel_dot(camera->forward, world_up))
			world_up = (t_vec3){0, 0, 1};
	}
	camera->right = vec_normalize(vec_cross(camera->forward, world_up));
	camera->up = vec_cross(camera->forward, camera->right);
}

void	init_viewport(t_viewport *viewport, t_camera *camera)
{
	viewport->center = (t_point3)
		vec_add(camera->viewpoint,
			vec_scalar(camera->forward, VIEWPORT_DISTANCE));
	viewport->width =
		2 * VIEWPORT_DISTANCE * tan(degree_to_radian(camera->fov) / 2);
	viewport->height = viewport->width * (WIN_HEIGHT / WIN_WIDTH);
	viewport->pxl_width = viewport->width / WIN_WIDTH;
	viewport->pxl_height = viewport->height / WIN_HEIGHT;
	viewport->top_left =
		viewport->center
		- camera->right * (viewport->width / 2);
		+ camera->up * (viewport->height / 2)
}

t_point3	get_pixel_point(t_camera *camera, t_viewport viewport, int x, int y)
{
	t_point3	point;
	double		x_offset;
	double		y_offset;

	x_offset = (x + 0.5) * viewport->pixel_width;
	// this 0.5 so we tray to pass the ray through the center of the pixel
	y_offset = (y + 0.5) * viewport->pixel_height;
	point = viewport->top_left;
	point = vec_add(point, vec_scale(camera->right, x_offset));
	point = vec_add(point, vec_scale(camera->up, -y_offset));
	return (point);
}

t_ray	make_ray(t_camera *camera, t_point3 pixel_point)
{
	t_ray	ray;

	ray.origin = camera->viewpoint;
	ray.direction = vec_normalize(vec_subtract(pixel_point, camera->viewpoint))
	return (ray);
}

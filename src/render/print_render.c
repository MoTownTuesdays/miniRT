/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_render.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 15:58:44 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/25 16:18:08 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	print_vec(t_vec3 v);
static void	print_point(t_point3 p);


void	test_rays(t_camera *cam, t_viewport *vp, int x, int y)
{
	t_point3	pixel;
	t_ray		ray;

	pixel = get_pixel_point(viewport, camera, 0, 0);
	ray = make_ray(camera, pixel);
	printf("TOP LEFT\n");
	print_point(pixel);
	print_vec(ray.direction);

	pixel = get_pixel_point(viewport, camera,
			width / 2, height / 2);
	ray = make_ray(camera, pixel);
	printf("CENTER\n");
	print_point(pixel);
	print_vec(ray.direction);

	pixel = get_pixel_point(viewport, camera,
			width - 1, height - 1);
	ray = make_ray(camera, pixel);
	printf("BOTTOM RIGHT\n");
	print_point(pixel);
	print_vec(ray.direction);
}

static void	print_point(t_point3 p)
{
	printf("Point: x=%f, y=%f, z=%f\n", p.x, p.y, p.z);
}

static void	print_vec(t_vec3 v)
{
	printf("Vector: x=%f, y=%f, z=%f\n", v.x, v.y, v.z);
}

